// Makes every panel page run on old browsers too (Chrome 30+, Android 4.x tablets), with no difference on new ones.
//   node web/oldweb.js            from firmware/: writes s2000_panel/web_es5.h (what the panel serves)
//                                 and build/web/*.html (the same pages) + build/web/emu/*.html (as an old browser sees them, for tests)
// What it does to each page:
//   code    -> ES5 (old-style JavaScript) with TypeScript, and compat.js goes first: it adds what old browsers lack, only where they lack it
//   colours -> #rgba / #rrggbbaa become rgba(), which every browser reads
//   CSS     -> -webkit- twins for transform/animation/user-select; min()/max()/env() get a plain value before them;
//              page colours kept in CSS variables (body / theme blocks) are written out per theme inside @supports not (--a:0) { },
//              simple grids get a flex copy inside @supports not (display:grid) { }. New browsers skip both blocks.
// Needs node and TypeScript. TS is looked for in TS_PATH, next to this file, in a global npm, or in the VS Code extension this PC has.
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.join(__dirname, '..'), SK = path.join(ROOT, 's2000_panel'), OUT = path.join(ROOT, 'build', 'web');
function need(name) {
  const tries = [process.env.TS_PATH, path.join(__dirname, 'node_modules'), process.env.APPDATA && path.join(process.env.APPDATA, 'npm', 'node_modules'),
    path.join(process.env.USERPROFILE || '', '.vscode/extensions/pythagoratechnologies.gpt-pilot-vs-code-0.2.32/ui/node_modules')].filter(Boolean);
  for (const t of tries) { try { return require(path.join(t, name)); } catch (e) {} }
  try { return require(name); } catch (e) {}
  throw new Error('oldweb.js needs ' + name + ' (npm i -g ' + name + ', or set TS_PATH to a node_modules folder that has it)');
}
const ts = need('typescript'), acorn = need('acorn');

// ---- the pages: where each one lives, and the name the panel serves it under
const PAGES = [
  { name: 'page', file: 'page.h', arr: 'WEB_PAGE' },
  { name: 'knobs', file: 'knobs.h', arr: 'WEB_KNOBS' },
  { name: 'space', file: 'space.h', arr: 'WEB_SPACE' },
  { name: 'sounds', file: 'sounds.h', arr: 'WEB_SOUNDS' },
  { name: 'update', file: 'fwupdate.h', arr: 'WEB_FORM' },
  { name: '303', file: '../../page_303/page_303.html', arr: 'WEB_303' },
  { name: 'drums', file: '../../page_drums/page_drums.html', arr: 'WEB_DRUMS' },
  { name: 'scope', file: '../../page_scope/page_scope.html', arr: 'WEB_SCOPE' },
  { name: 'mods', file: '../../page_mods/page_mods.html', arr: 'WEB_MODS' },
  { name: 'analog', file: '../../page_analog/page_analog.html', arr: 'WEB_ANALOG' },
  { name: 'juno', file: '../../page_juno/page_juno.html', arr: 'WEB_JUNO' },
  { name: 'rs', file: 'rs.h', arr: 'WEB_RSJS', js: true },
];
function source(p) {
  const t = fs.readFileSync(path.join(SK, p.file), 'utf8').replace(/\r\n/g, '\n');
  if (!p.file.endsWith('.h')) return t;
  const m = /R"(\w+)\(/.exec(t), end = t.indexOf(')' + m[1] + '"', m.index);
  return t.slice(m.index + m[0].length, end);
}

// ---- colours: #rgba and #rrggbbaa -> rgba(), anywhere in the page (CSS, style="", JS strings)
const hex = s => s.replace(/(^|[^\w&])#([0-9a-fA-F]{8}|[0-9a-fA-F]{4})(?![\w-])/g, (m, a, h) => {
  const v = h.length == 4 ? h.split('').map(c => parseInt(c + c, 16)) : [0, 2, 4, 6].map(i => parseInt(h.substr(i, 2), 16));
  return a + 'rgba(' + v[0] + ',' + v[1] + ',' + v[2] + ',' + +(v[3] / 255).toFixed(3) + ')';
});

// ---- a small CSS reader/writer. A node is {sel, d:[[prop,value]]} or {at, kids} or {at, raw}
function parseCSS(s) {
  s = s.replace(/\/\*[\s\S]*?\*\//g, '');
  let i = 0;
  function block() {
    const out = [];
    for (;;) {
      while (i < s.length && /\s/.test(s[i])) i++;
      if (i >= s.length || s[i] == '}') { i++; return out; }
      let j = i, q = 0;
      while (j < s.length && s[j] != '{' && !(s[j] == ';' && !q)) { if (s[j] == '(') q++; if (s[j] == ')') q--; j++; }
      const pre = s.slice(i, j).trim();
      if (s[j] == ';') { out.push({ at: pre, raw: null }); i = j + 1; continue; }
      i = j + 1;
      if (/^@(media|supports)/.test(pre)) { out.push({ at: pre, kids: block() }); continue; }
      let k = i, depth = 1;
      while (k < s.length && depth) { if (s[k] == '{') depth++; else if (s[k] == '}') depth--; k++; }
      const body = s.slice(i, k - 1); i = k;
      if (pre[0] == '@') out.push({ at: pre, raw: body });
      else out.push({ sel: pre, d: decls(body) });
    }
  }
  return block();
}
function decls(b) {
  const out = []; let q = 0, st = 0, str = '';
  for (let i = 0; i <= b.length; i++) {
    const c = b[i];
    if (str) { if (c == str) str = ''; continue; }
    if (c == '"' || c == "'") str = c; else if (c == '(') q++; else if (c == ')') q--;
    else if ((c == ';' && !q) || i == b.length) {
      const x = b.slice(st, i).trim(); st = i + 1;
      const k = x.indexOf(':'); if (k > 0) out.push([x.slice(0, k).trim(), x.slice(k + 1).trim()]);
    }
  }
  return out;
}
const writeCSS = ns => ns.map(n => n.sel != null ? (n.d.length ? n.sel + '{' + n.d.map(d => d[0] + ':' + d[1]).join(';') + '}' : '')
  : n.kids ? n.at + '{' + writeCSS(n.kids) + '}' : n.raw == null ? n.at + ';' : n.at + '{' + n.raw + '}').join('\n');

// splits a,b,c at depth 0
function args(s) { const o = []; let q = 0, st = 0; for (let i = 0; i < s.length; i++) { if (s[i] == '(') q++; else if (s[i] == ')') q--; else if (s[i] == ',' && !q) { o.push(s.slice(st, i).trim()); st = i + 1; } } o.push(s.slice(st).trim()); return o; }
// replaces fn(...) calls with f(argumentList)
function mapCalls(v, names, f) {
  const re = new RegExp('(^|[^\\w-])(' + names + ')\\(');
  for (let guard = 0; guard < 50; guard++) {
    const m = re.exec(v); if (!m) return v;
    const a = m.index + m[1].length, o = a + m[2].length; let q = 0, e = o;
    for (; e < v.length; e++) { if (v[e] == '(') q++; else if (v[e] == ')' && !--q) break; }
    v = v.slice(0, a) + f(m[2], args(v.slice(o + 1, e))) + v.slice(e + 1);
  }
  return v;
}
const PREFIX = /^(transform|transform-origin|animation(-[a-z-]+)?|user-select|appearance|filter|backface-visibility|perspective|box-decoration-break|background-clip)$/;
// one declaration -> what old browsers need around it (new browsers read the last one and get the same thing)
function fixDecl(p, v, out) {
  if (p == 'inset') { const a = v.split(/\s+/), t = a[0], r = a[1] || t, b = a[2] || t, l = a[3] || r; out.push(['top', t], ['right', r], ['bottom', b], ['left', l]); return; }
  if (/(^|[^\w-])(min|max|clamp|env)\(/.test(v) && !/var\(/.test(v)) {
    const plain = mapCalls(v, 'min|max|clamp|env', (f, a) => f == 'clamp' ? a[1] : f == 'env' ? (a[1] || '0px') : a.find(x => !/env\(/.test(x)) || a[0]);
    out.push([p, plain]);
  }
  if (PREFIX.test(p)) out.push(['-webkit-' + p, v.replace(/\btransform\b/g, '-webkit-transform')]);
  if (p == 'transition' && /\btransform\b/.test(v)) out.push(['-webkit-transition', v.replace(/\btransform\b/g, '-webkit-transform')]);
  out.push([p, v]);
}
function fixNodes(ns) {
  const out = [];
  for (const n of ns) {
    if (n.sel != null) { const d = []; for (const [p, v] of n.d) fixDecl(p, v, d); out.push({ sel: n.sel, d }); }
    else if (n.kids) out.push({ at: n.at, kids: fixNodes(n.kids) });
    else if (/^@keyframes/.test(n.at)) {
      const inner = writeCSS(fixNodes(parseCSS(n.raw)));
      out.push({ at: n.at.replace('@keyframes', '@-webkit-keyframes'), raw: inner }, { at: n.at, raw: inner });
    } else out.push(n);
  }
  return out;
}

// ---- CSS variables for old browsers. Global ones (set on :root/html/body, themes = body[...]) are written out per theme.
const GLOBAL = /^(:root|html|body)(\[[^\]]+\]|\.[\w-]+)*$/;
function varsPass(ns, report, dyn) {
  const defs = [];   // [selector, {name: value}] in page order, global only
  (function walk(list) { for (const n of list) { if (n.kids) walk(n.kids); else if (n.sel != null) {
    const v = n.d.filter(d => d[0].startsWith('--')); if (!v.length) continue;
    for (const s of n.sel.split(',').map(x => x.trim())) {
      if (GLOBAL.test(s)) defs.push([s, Object.fromEntries(v)]);
      else report.push('variable set on "' + s + '": not global, old browsers will not see ' + v.map(d => d[0]).join(' '));
    }
  } } })(ns);
  const base = defs.filter(d => /^(:root|html|body)$/.test(d[0])), themes = [...new Set(defs.filter(d => !/^(:root|html|body)$/.test(d[0])).map(d => d[0]))];
  const look = (theme, name, seen = {}) => {
    if (seen[name]) return null; seen[name] = 1;
    let v = null;
    for (const [s, o] of base) if (o[name] != null) v = o[name];
    if (theme) for (const [s, o] of defs) if (s == theme && o[name] != null) v = o[name];
    return v == null ? null : resolve(theme, v, seen);
  };
  const resolve = (theme, v, seen = {}) => mapCalls(v, 'var', (f, a) => { const r = look(theme, a[0], Object.assign({}, seen)); return r != null ? r : (a[1] != null ? resolve(theme, a.slice(1).join(','), seen) : 'VAR_MISSING'); });
  const used = v => (v.match(/var\(--[\w-]+/g) || []).map(x => x.slice(4));
  const deps = (theme, names, acc = new Set()) => { for (const n of names) { if (acc.has(n)) continue; acc.add(n); const raw = (defs.filter(d => d[0] == theme || base.includes(d)).map(d => d[1][n]).filter(x => x != null)); for (const r of raw) deps(theme, used(r), acc); } return acc; };
  const prefixSel = (theme, sel) => sel.split(',').map(s => s.trim()).map(s => /^(body|html|:root)\b/.test(s) && !/^(body|html|:root)[\w-]/.test(s) ? s.replace(/^(body|html|:root)(\[[^\]]+\]|\.[\w-]+)*/, theme) : theme + ' ' + s).join(',');
  function build(list) {
    const out = [];
    for (const n of list) {
      if (n.kids) { const k = build(n.kids); if (k.length) out.push({ at: n.at, kids: k }); continue; }
      if (n.sel == null) continue;
      const vd = n.d.filter(d => !d[0].startsWith('--') && /var\(--/.test(d[1])); if (!vd.length) continue;
      const names = [...new Set(vd.flatMap(d => used(d[1])))];
      const missing = names.filter(x => look(null, x) == null && !defs.some(d => d[1][x] != null) && !(dyn || []).includes(x));
      if (missing.length) { const fb = vd.every(d => mapCalls(d[1], 'var', (f, a) => a[1] != null ? 'x' : 'VAR_MISSING').indexOf('VAR_MISSING') < 0); if (!fb) report.push('"' + n.sel + '" uses ' + missing.join(' ') + ', which no global rule sets: set it from code instead'); }
      const dec = [], baseD = vd.map(d => [d[0], resolve(null, d[1])]).filter(d => d[1].indexOf('VAR_MISSING') < 0);
      for (const [p, v] of baseD) fixDecl(p, v, dec);
      if (dec.length) out.push({ sel: n.sel, d: dec });
      for (const th of themes) {
        const dd = [...deps(th, names)]; if (!dd.some(x => defs.some(d => d[0] == th && d[1][x] != null))) continue;
        const td = [], tv = vd.map(d => [d[0], resolve(th, d[1])]).filter(d => d[1].indexOf('VAR_MISSING') < 0);
        for (const [p, v] of tv) fixDecl(p, v, td);
        if (td.length) out.push({ sel: prefixSel(th, n.sel), d: td });
      }
    }
    return out;
  }
  const extra = build(ns);
  return { extra, defs };
}

// ---- simple grids for browsers without grid: rows of equal (or fr/px) columns become wrapped flex rows
function gridPass(ns, report, gf) {
  const out = [], hand = new Set();
  (function find(list, wrap) { for (const n of list) { if (n.kids) { if (/^@supports\s+not\s*\(display:\s*grid\)/.test(n.at)) (function g(k, w) { for (const x of k) { if (x.kids) g(x.kids, x.at); else if (x.sel) for (const s of x.sel.split(',')) hand.add((w || '') + '|' + s.trim()); } })(n.kids, wrap); else find(n.kids, n.at); } } })(ns, null);
  function cols(v) {
    v = v.replace(/repeat\((\d+),\s*((?:[^()]|\([^()]*\))+)\)/g, (m, n, x) => Array(+n).fill(x.trim()).join(' '));
    const a = v.split(/\s+(?![^(]*\))/).filter(Boolean).map(x => x.replace(/^minmax\([^,]+,\s*([\d.]+fr)\)$/, '$1'));
    return a.every(x => /^[\d.]+fr$|^[\d.]+px$|^auto$/.test(x)) ? a.map(x => /fr/.test(x) ? { fr: parseFloat(x) } : x == 'auto' ? { auto: 1 } : { px: parseFloat(x) }) : null;
  }
  (function walk(list, wrap) {
    for (const n of list) {
      if (n.kids) { if (!/^@supports/.test(n.at)) walk(n.kids, n.at); continue; }
      if (n.sel == null) continue;
      const g = Object.fromEntries(n.d), disp = g.display;
      const spans = n.d.find(d => /^grid-(column|row|area)$/.test(d[0]));
      if (spans) report.push('"' + n.sel + '" places itself on the grid (' + spans.join(':') + '): check by eye');
      if (disp != 'grid' && disp != 'inline-grid' && !(g['grid-template-columns'] && g['grid-template-columns'] != 'none')) continue;
      if (n.sel.split(',').some(s => hand.has((wrap || '') + '|' + s.trim()))) continue;
      let gv = g.gap || g['grid-gap'] || g['column-gap'];
      if (!gv) { const base = []; (function f(l) { for (const x of l) { if (x.kids) f(x.kids); else if (x.sel) { const o = Object.fromEntries(x.d); if (o.display == 'grid' && !o['grid-template-columns'] && o.gap && /^\.[\w-]+$/.test(x.sel)) base.push(o.gap); } } })(ns);
        if (base.length == 1 && /^\.[\w-]+$/.test(n.sel)) gv = base[0]; }
      const gap = (gv || '0').split(/\s+/), rg = gap[0], cg = gap[1] || gap[0];
      const tc = g['grid-template-columns'], c = tc ? cols(tc) : [{ fr: 1 }];
      if (!c || g['grid-template-areas'] || g['grid-auto-flow'] == 'column') { report.push('"' + n.sel + '" is a grid the converter cannot copy: ' + (tc || g['grid-auto-flow'])); continue; }
      const N = c.length, frs = c.reduce((s, x) => s + (x.fr || 0), 0), px = c.reduce((s, x) => s + (x.px || 0), 0);
      const r = [];
      const S = n.sel.split(',').map(s => s.trim());
      const each = suf => S.map(s => s + suf).join(',');
      r.push({ sel: n.sel, d: [['display', N == 1 ? 'block' : '-webkit-flex'], ['display', N == 1 ? 'block' : 'flex'], ['-webkit-flex-wrap', 'wrap'], ['flex-wrap', 'wrap']].concat(g['align-items'] ? [['-webkit-align-items', g['align-items']], ['align-items', g['align-items']]] : []) });
      if (N == 1) { if (rg != '0') r.push({ sel: each('>*+*'), d: [['margin-top', rg]] }); }
      else if (c.some(x => x.auto)) {   // one row of columns, some as wide as what is in them
        r[0].d = r[0].d.filter(d => !/wrap/.test(d[0]));
        c.forEach((x, i) => r.push({ sel: each('>*:nth-child(' + (i + 1) + ')'), d: [['-webkit-flex', x.fr ? x.fr + ' 1 0px' : 'none'], ['flex', x.fr ? x.fr + ' 1 0px' : 'none'], ['min-width', '0']].concat(x.px ? [['width', x.px + 'px']] : []).concat(i < N - 1 ? [['margin-right', cg]] : []) }));
      } else {
        if (gf && c.every(x => x.fr)) gf.push([n.sel, wrap ? wrap.replace(/^@media\s*/, '') : '', c.map(x => x.fr), parseFloat(cg) || 0]);   // compat.js widens a column for a long word, like a grid does
        c.forEach((x, i) => {
          const w = x.px ? x.px + 'px' : 'calc((100% - ' + (px + (N - 1) * parseFloat(cg)) + 'px) * ' + +(x.fr / frs).toFixed(5) + ')';
          r.push({ sel: each('>*:nth-child(' + N + 'n+' + (i + 1) + ')'), d: [['width', w], ['-webkit-flex', 'none'], ['flex', 'none'], ['margin-right', i < N - 1 ? cg : '0'], ['margin-top', '0'], ['margin-left', '0']] });
        });
        if (rg != '0') r.push({ sel: each('>*:nth-child(n+' + (N + 1) + ')'), d: [['margin-top', rg]] });
      }
      out.push(wrap ? { at: wrap, kids: r } : r);
    }
  })(ns, null);
  return out.flat();
}
// flex rows with gap: old browsers have no gap in flex, give the children a margin
function flexGapPass(ns) {
  const out = [];
  (function walk(list, wrap) {
    for (const n of list) {
      if (n.kids) { walk(n.kids, n.at); continue; }
      if (n.sel == null) continue;
      const g = Object.fromEntries(n.d); if (!/flex/.test(g.display || '') || !g.gap) continue;
      const gp = g.gap.split(/\s+/), col = /column/.test(g['flex-direction'] || ''), wr = /wrap/.test(g['flex-wrap'] || '');
      const r = [{ sel: n.sel.split(',').map(s => s.trim() + '>*+*').join(','), d: [[col ? 'margin-top' : 'margin-left', col ? gp[0] : (gp[1] || gp[0])]] }];
      if (wr && !col) r.push({ sel: n.sel.split(',').map(s => s.trim() + '>*').join(','), d: [['margin-bottom', gp[0]]] });
      out.push(wrap ? { at: wrap, kids: r } : r);
    }
  })(ns, null);
  return out.flat();
}

// ---- one <style> block
function doCSS(css, report, all, dyn) {
  const ns = parseCSS(css);
  (function walk(list) { for (const n of list) { if (n.kids) { if (!/^@supports/.test(n.at)) walk(n.kids); } else if (n.sel != null) { if (n.d.some(d => !d[0].startsWith('--') && /var\(--/.test(d[1]))) all.rules.push([n.sel, n.d.filter(d => !d[0].startsWith('--'))]); for (const [p, v] of n.d) {
    if (p == 'touch-action' && v == 'none') all.ta.push(n.sel);
    if (p == 'aspect-ratio') all.ar.push([n.sel, v.split('/').map(Number).reduce((a, b) => a / b)]);
  } } } })(ns);
  const { extra, defs } = varsPass(ns, report, dyn);
  all.defs.push(...defs);
  const grid = gridPass(ns, report, all.gf), fg = flexGapPass(ns);
  let t = writeCSS(fixNodes(ns));
  if (extra.length) t += '\n@supports not (--a:0){' + writeCSS(extra) + '}';
  if (grid.length || fg.length) t += '\n@supports not (display:grid){' + writeCSS(fg) + '\n' + writeCSS(grid) + '}';
  return t;
}

// ---- code
const WINDOW = fs.readFileSync(path.join(__dirname, 'window_names.txt'), 'utf8').split(/\s+/).filter(Boolean);
function doJS(js, where, report) {
  // colours written the new way (no commas: hsl(30 100% 50%)): old browsers throw on them in canvas and ignore them in styles
  for (const m of js.matchAll(/\b(hsla?|rgba?)\((?![^()]*,)[^()]*\s[^()]*\)/g)) report.push(where + ': colour without commas, old browsers cannot read it: ' + m[0]);

  // the page as written must be good JavaScript for a new browser too (a name made twice stops the whole script there)
  try { acorn.parse(js, { ecmaVersion: 'latest', sourceType: 'script', allowAwaitOutsideFunction: false }); } catch (e) { report.push(where + ': not valid JavaScript as written: ' + e.message + ' near ' + JSON.stringify(js.slice(Math.max(0, e.pos - 50), e.pos + 30))); }
  const r = ts.transpileModule(js, { reportDiagnostics: true, compilerOptions: { target: ts.ScriptTarget.ES5, downlevelIteration: true, removeComments: true, newLine: ts.NewLineKind.LineFeed, noEmitHelpers: false } });
  for (const d of r.diagnostics || []) report.push(where + ': ' + ts.flattenDiagnosticMessageText(d.messageText, '\n'));
  let out = r.outputText;
  let tree;
  try { tree = acorn.parse(out, { ecmaVersion: 5 }); } catch (e) { report.push(where + ': not ES5 after converting: ' + e.message + ' near ' + JSON.stringify(out.slice(Math.max(0, e.pos - 60), e.pos + 40))); return out; }
  for (const st of tree.body) {
    const names = st.type == 'FunctionDeclaration' ? [st.id.name] : st.type == 'VariableDeclaration' ? st.declarations.map(d => d.id.name) : [];
    for (const n of names) if (WINDOW.includes(n) || /^on[a-z]+$/.test(n)) report.push(where + ': top-level name "' + n + '" is a built-in browser name (old browsers would clash): rename it');
  }
  return out;
}

// ---- a whole page
const COMPAT = fs.readFileSync(path.join(__dirname, 'compat.js'), 'utf8');
let compatES5 = null;
function page(p, report) {
  let t = hex(source(p));
  const all = { defs: [], ta: [], rules: [], ar: [], gf: [] };
  if (p.js) return doJS(t, p.name, report);
  t = t.replace(/<script>try\{if\(!\/full\/[\s\S]*?<\/script>/, '');                               // the old "go to /lite" jump
  const dyn = [...new Set((t.match(/setProperty\(\s*['"](--[\w-]+)/g) || []).map(x => x.replace(/.*['"]/, '')))];
  t = t.replace(/<style>([\s\S]*?)<\/style>/g, (m, css) => '<style>' + doCSS(css, report, all, dyn) + '</style>');
  t = t.replace(/ style="([^"]*)"/g, (m, s) => { const d = []; for (const [a, b] of decls(s)) fixDecl(a, b, d); return ' style="' + d.map(x => x[0] + ':' + x[1]).join(';') + '"'; });
  let k = 0;
  t = t.replace(/<script>([\s\S]*?)<\/script>/g, (m, js) => '<script>' + doJS(js, p.name + ' script ' + ++k, report) + '</script>');
  if (compatES5 == null) compatES5 = doJS(COMPAT, 'compat.js', report);
  const dynRules = all.rules.filter(r => dyn.some(n => r[1].some(d => d[1].includes('var(' + n))));
  const vars = (all.defs.length ? 'window.__CSSV=' + JSON.stringify(all.defs) + ';' : '') + (dynRules.length ? 'window.__CSSR=' + JSON.stringify(dynRules) + ';' : '')
    + (all.ta.length ? 'window.__TA=' + JSON.stringify(all.ta) + ';' : '') + (all.ar.length ? 'window.__AR=' + JSON.stringify(all.ar) + ';' : '') + (all.gf.length ? 'window.__GF=' + JSON.stringify(all.gf) + ';' : '');
  const head = '<script>' + vars + compatES5 + '</script>';
  const at = t.indexOf('<meta charset=utf-8>');
  if (at < 0) report.push(p.name + ': no <meta charset=utf-8> to put the compat script after');
  return t.slice(0, at + 20) + head + t.slice(at + 20);
}

// ---- what an old browser makes of a page (only for tests: the build never uses this)
const OLD_PROPS = /^(gap|row-gap|column-gap|grid.*|aspect-ratio|inset|place-.*|touch-action|overscroll-behavior.*|scroll-behavior|backdrop-filter|mix-blend-mode|isolation|object-fit|object-position|contain|transform|transform-origin|animation.*|user-select|appearance|filter|backface-visibility|perspective)$/;
const OLD_VALUES = /var\(|(^|[^\w-])(min|max|clamp|env|conic-gradient|repeating-conic-gradient|fit-content)\(|^(grid|inline-grid|contents|flow-root)$|\bspace-evenly\b|\bsticky\b|\b(max|min|fit)-content\b|\d(dvh|svh|lvh)\b|(hsl|rgb)a?\(\s*[\d.]+(deg)?\s+[\d.]/;
const OLD_SEL = /:(focus-visible|is|where|has|not\([^)]*[\s>+~:.\[][^)]*\))|::placeholder|:focus-within/;
function emulate(t) {
  const strip = ns => ns.map(n => {
    if (n.kids) { if (/^@supports\s+not\b/.test(n.at)) return n.kids; if (/^@supports/.test(n.at)) return []; return [{ at: n.at, kids: strip(n.kids).flat() }]; }
    if (n.sel == null) return /^@keyframes/.test(n.at) ? [] : [n];
    if (OLD_SEL.test(n.sel)) return [];
    return [{ sel: n.sel, d: n.d.filter(([p, v]) => !p.startsWith('--') && !OLD_PROPS.test(p) && !OLD_VALUES.test(v)) }];
  }).flat();
  t = t.replace(/<style>([\s\S]*?)<\/style>/g, (m, css) => '<style>' + writeCSS(strip(parseCSS(css)).flat()) + '</style>');
  t = t.replace(/ style="([^"]*)"/g, (m, s) => ' style="' + decls(s).filter(([p, v]) => !OLD_PROPS.test(p) && !OLD_VALUES.test(v)).map(x => x[0] + ':' + x[1]).join(';') + '"');
  const at = t.indexOf('<meta charset=utf-8>') + 20;
  return t.slice(0, at) + '<script src=/oldapi.js></script>' + t.slice(at);
}

// ---- go
const report = [], made = {};
for (const p of PAGES) made[p.name] = page(p, report);
fs.mkdirSync(path.join(OUT, 'emu'), { recursive: true });
fs.mkdirSync(path.join(OUT, 'src'), { recursive: true });   // the pages as written, for web/shots.py src: a new browser must show them the same as build/web
for (const p of PAGES) {
  fs.writeFileSync(path.join(OUT, p.name + (p.js ? '.js' : '.html')), made[p.name]);
  fs.writeFileSync(path.join(OUT, 'src', p.name + (p.js ? '.js' : '.html')), source(p));
  fs.writeFileSync(path.join(OUT, 'emu', p.name + (p.js ? '.js' : '.html')), p.js ? made[p.name] : emulate(made[p.name]));
}
let h = '// Every panel page as the panel serves it: made by web/oldweb.js from the page sources (page.h, knobs.h, space.h, sounds.h,\n// fwupdate.h, rs.h, page_303.html, page_drums.html, page_scope.html, page_mods.html, page_analog.html, page_juno.html). Change those, not this. It runs on old browsers too.\n#pragma once\n';
for (const p of PAGES) {
  const d = 'W' + p.arr.slice(4, 8);
  if (made[p.name].includes(')' + d + '"')) throw new Error(p.name + ' holds the end mark ' + d);
  h += 'static const char ' + p.arr + '[] PROGMEM = R"' + d + '(' + made[p.name] + ')' + d + '";\n';
}
fs.writeFileSync(path.join(SK, 'web_es5.h'), h);
const sz = PAGES.map(p => p.name + ' ' + (made[p.name].length / 1024).toFixed(1) + 'K').join(', ');
console.log('web_es5.h: ' + sz);
if (report.length) { console.log('\nTO CHECK:\n' + report.map(x => '  ' + x).join('\n')); }
process.exitCode = report.some(x => /not ES5|not valid JavaScript as written|colour without commas|built-in browser name|which no global rule|no <meta/.test(x)) ? 1 : 0;
