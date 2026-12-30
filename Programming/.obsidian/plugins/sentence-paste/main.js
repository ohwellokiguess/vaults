const { Plugin, PluginSettingTab, Setting, htmlToMarkdown } = require('obsidian');

function Format(text, separator) {
    const segmenter = new Intl.Segmenter('ru', { granularity: 'sentence' });
    let fence = null;
    return text.split(/\r?\n/).map(line => {
        const marker = /^\s*(`{3,}|~{3,})/.exec(line);
        if (marker) {
            if (!fence) fence = marker[1];
            else if (marker[1][0] === fence[0] && marker[1].length >= fence.length && /^\s*(`{3,}|~{3,})\s*$/.test(line)) fence = null;
            return line;
        }
        if (fence || /^(\t| {4}|\s*(?:#|>|[-*+]\s|\d+[.)]\s|\|))/.test(line)) return line;
        if (!line.trim() || / {2,}$/.test(line)) return line;
        // Mask inline constructs without removing their sentence-ending punctuation.
        const protectedParts = [];
        const pattern = /(`+)(.*?)\1(?!`)|!?\[\[[^\]\n]+\]\]|!?\[[^\]\n]*\]\((?:[^()\n]|\([^()\n]*\))*\)|<[^>\n]+>|\$[^$\n]+\$|\\[^\n]|https?:\/\/[^\s]+|\b\d+(?:\.\d+)+|(?:т\.\s*[дпек]\.|и\s+т\.\s*[дп]\.)|\b[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)+/gi;
        const masked = line.replace(pattern, value => {
            const token = `\uE000${protectedParts.length}\uE001`;
            protectedParts.push(value);
            return token;
        });
        // Closing emphasis markers belong to the preceding sentence.
        const normalized = masked;
        const boundaries = new Set();
        for (const part of segmenter.segment(normalized)) {
            const end = part.index + part.segment.length;
            if (end < normalized.length) boundaries.add(end);
        }
        // Intl.Segmenter can miss boundaries followed by Markdown delimiters.
        const endings = /[.!?…]+["»”’)*_~]*[ \t]+(?=(?:[*_~]+)?[\p{Lu}\p{N}])/gu;
        for (const match of normalized.matchAll(endings)) {
            boundaries.add(match.index + match[0].length);
        }
        let result = '', start = 0;
        for (const end of [...boundaries].sort((a,b) => a-b)) {
            if (!/\s$/.test(normalized.slice(0,end))) continue;
            const left = normalized.slice(start,end).trimEnd();
            if (!/[.!?…][.!?…"»”’)*_~]*$/.test(left)) continue;
            // Do not split inside an open emphasis span.
            if (separator === '\n\n' && /(?:\*\*|__|~~|\*|_)/.test(left)) {
                const markers = left.match(/\*\*|__|~~|\*|_/g) || [];
                if ([...new Set(markers)].some(m => markers.filter(x => x === m).length % 2)) continue;
            }
            result += left + separator;
            start = end;
        }
        return (result + normalized.slice(start)).replace(/\uE000(\d+)\uE001/g, (_, n) => protectedParts[Number(n)]);
    }).join('\n');
}

function InCode(editor) {
    const from = editor.getCursor('from');
    const to = editor.getCursor('to');
    let fence = null;
    for (let n = 0; n <= to.line; n++) {
        const line = editor.getLine(n);
        const m = /^\s*(`{3,}|~{3,})/.exec(line);
        if (n >= from.line && (fence || m || /^(\t| {4})/.test(line))) return true;
        if (m) {
            if (!fence) fence = m[1];
            else if (m[1][0] === fence[0] && m[1].length >= fence.length && /^\s*(`{3,}|~{3,})\s*$/.test(line)) fence = null;
        }
    }
    if (from.line !== to.line) return true;
    const line = editor.getLine(from.line);
    // Conservatively skip any destination line containing inline code.
    return line.includes('`');
}

module.exports = class extends Plugin {
    async onload() {
        this.settings = Object.assign({ paragraph: false }, await this.loadData());
        this.addSettingTab(new class extends PluginSettingTab {
            constructor(app, plugin) { super(app, plugin); this.plugin = plugin; }
            display() {
                this.containerEl.empty();
                new Setting(this.containerEl).setName('Пустая строка между предложениями').addToggle(toggle => toggle.setValue(this.plugin.settings.paragraph).onChange(async value => {
                    this.plugin.settings.paragraph = value;
                    await this.plugin.saveData(this.plugin.settings);
                }));
            }
        }(this.app, this));
        this.registerEvent(this.app.workspace.on('editor-paste', (event, editor) => {
            if (event.defaultPrevented || !event.clipboardData || InCode(editor)) return;
            const clipboard = event.clipboardData;
            // Leave actual image/file pastes to Obsidian.
            if (clipboard.files?.length || Array.from(clipboard.items || []).some(item => item.kind === 'file')) return;
            const plain = clipboard.getData('text/plain');
            const html = clipboard.getData('text/html');
            let text = plain;
            // Prefer existing Markdown source over HTML representations.
            const hasMarkdown = /(?:^|\n)\s*(?:#{1,6}\s|>\s|```|~~~|[-*+]\s)|\*\*|__|`|\[\[|\]\(|~~/.test(plain);
            if (html && !hasMarkdown) {
                if (typeof htmlToMarkdown !== 'function') return;
                try {
                    text = htmlToMarkdown(html) || plain;
                } catch (_) {
                    return;
                }
            }
            if (!text || typeof Intl.Segmenter !== 'function') return;
            const result = Format(text, this.settings.paragraph ? '\n\n' : '\n');
            if (result === plain) return;
            event.preventDefault();
            editor.replaceSelection(result);
        }));
    }
};
