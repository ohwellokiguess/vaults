const { Plugin, PluginSettingTab, Setting } = require('obsidian');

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
        const protectedParts = [];
        const masked = line.replace(/(`+)(.*?)\1(?!`)|https?:\/\/[^\s]+|\b\d+(?:\.\d+)+|(?:т\.\s*[дпек]\.|и\s+т\.\s*[дп]\.)|\b[A-Za-z_]\w*(?:\.[A-Za-z_]\w*)+/gi, value => {
            protectedParts.push(value);
            return `\uE000${protectedParts.length - 1}\uE001`;
        });
        return Array.from(segmenter.segment(masked), x => x.segment.trim()).filter(Boolean).join(separator).replace(/\uE000(\d+)\uE001/g, (_, n) => protectedParts[Number(n)]);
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
            const text = event.clipboardData.getData('text/plain');
            if (!text || typeof Intl.Segmenter !== 'function') return;
            const result = Format(text, this.settings.paragraph ? '\n\n' : '\n');
            if (result === text) return;
            event.preventDefault();
            editor.replaceSelection(result);
        }));
    }
};
