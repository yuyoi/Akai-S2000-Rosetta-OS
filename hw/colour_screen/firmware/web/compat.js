// compat.js: what old browsers (Chrome 30+, Android 4.x tablets) lack, put in front of every panel page by oldweb.js.
// It only fills gaps: a new browser keeps everything of its own, so it does nothing there.
(function () {
  var W = window, D = document, O = Object;
  function def(o, n, v) { if (o && !(n in o)) try { O.defineProperty(o, n, { value: v, writable: true, configurable: true }); } catch (e) { o[n] = v; } }
  function each(list, f) { for (var i = 0; i < list.length; i++) f(list[i], i); }

  // ---- an old browser's script errors go to the panel (GET /jserr shows them): an old tablet has no console to look at
  var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
  var tell = function (s) { if (told[s] || nTold > 15) return; told[s] = 1; nTold++; try { var x = new XMLHttpRequest(); x.open('POST', '/jserr', true); x.setRequestHeader('Content-Type', 'text/plain'); x.send(location.pathname + ' | ' + s); } catch (e) {} };
  if (oldOne) {
    W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
    W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
    W.__tell = tell;
  }

  // ---- Symbol.iterator, so for..of and [...x] work on arrays, strings, node lists, Map, Set
  if (typeof W.Symbol != 'function') { var sid = 0; W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; }; W.Symbol.iterator = '@@iterator'; }
  var IT = W.Symbol.iterator;
  function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
  each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array],
    function (C) { if (C) def(C.prototype, IT, arrIter); });

  // ---- Map and Set (small, enough for the pages)
  function Coll(kind) {
    function C(src) { this._k = []; this._v = []; var self = this; if (src) Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
    var P = C.prototype;
    P._i = function (k) { for (var i = 0; i < this._k.length; i++) if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i])) return i; return -1; };
    P.has = function (k) { return this._i(k) >= 0; };
    P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
    P.set = function (k, v) { var i = this._i(k); if (i < 0) { this._k.push(k); this._v.push(v); } else this._v[i] = v; return this; };
    P.add = function (k) { return this.set(k, k); };
    P['delete'] = function (k) { var i = this._i(k); if (i < 0) return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
    P.clear = function () { this._k = []; this._v = []; };
    P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++) f.call(t, this._v[i], this._k[i], this); };
    O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
    P.keys = function () { return arrIter.call(this._k.slice()); };
    P.values = function () { return arrIter.call(this._v.slice()); };
    P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
    P[IT] = kind ? P.values : P.entries;
    return C;
  }
  if (!W.Map) W.Map = Coll(0);
  if (!W.Set) W.Set = Coll(1);

  // ---- Promise
  if (!W.Promise) {
    // promise callbacks run right after the current script, like a new browser does (a MutationObserver tick), not 4+ ms later
    var MO = W.MutationObserver || W.WebKitMutationObserver, later;
    if (MO) { var q = [], tick = D.createTextNode(''), flip = 0; new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++) a[i](); }).observe(tick, { characterData: true });
      later = function (f) { q.push(f); if (q.length == 1) tick.data = (flip ^= 1) ? 'a' : 'b'; }; }
    else later = function (f) { setTimeout(f, 0); };
    var Pr = function (run) {
      var self = this; self._s = 0; self._q = [];
      function settle(s, v) { if (self._s) return; if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) { var t; try { t = v.then; } catch (e) { return settle(2, e); } if (typeof t == 'function') { var done = 0; try { t.call(v, function (x) { if (!done++) settle(1, x); }, function (x) { if (!done++) settle(2, x); }); } catch (e) { if (!done++) settle(2, e); } return; } }
        self._s = s; self._v = v; var q = self._q; self._q = []; if (s == 2 && W.__tell) setTimeout(function () { if (!self._h) W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0); each(q, function (h) { later(h); }); }
      try { run(function (v) { settle(1, v); }, function (e) { settle(2, e); }); } catch (e) { settle(2, e); }
    };
    Pr.prototype.then = function (ok, no) {
      var self = this; self._h = 1;
      return new Pr(function (res, rej) {
        function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function') return (self._s == 1 ? res : rej)(self._v); try { res(f(self._v)); } catch (e) { rej(e); } }
        if (self._s) later(h); else self._q.push(h);
      });
    };
    Pr.prototype['catch'] = function (no) { return this.then(null, no); };
    Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
    Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
    Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
    Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n) res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n) res(out); }, rej); }); }); };
    Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
    W.Promise = Pr;
  }

  // ---- arrays, strings, numbers, objects
  def(Array, 'from', function (x, f, t) { var a = []; if (x == null) return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) { var it = typeof x[IT] == 'function' ? x[IT]() : x, s; while (!(s = it.next()).done) a.push(s.value); } else for (var i = 0; i < x.length; i++) a.push(x[i]); return f ? a.map(f, t) : a; });
  def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
  var AP = Array.prototype;
  def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++) if (this[i] === x || (x !== x && this[i] !== this[i])) return true; return false; });
  def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++) if (f.call(t, this[i], i, this)) return this[i]; });
  def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++) if (f.call(t, this[i], i, this)) return i; return -1; });
  def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--) if (f.call(t, this[i], i, this)) return this[i]; });
  def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--) if (f.call(t, this[i], i, this)) return i; return -1; });
  def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++) this[i] = v; return this; });
  def(AP, 'flat', function (d) { d = d == null ? 1 : d; return this.reduce(function (a, x) { return a.concat(Array.isArray(x) && d > 0 ? x.flat(d - 1) : [x]); }, []); });
  def(AP, 'flatMap', function (f, t) { return this.map(f, t).flat(); });
  def(AP, 'at', function (i) { i = Math.trunc(i) || 0; return this[i < 0 ? this.length + i : i]; });
  def(AP, 'keys', function () { return arrIter.call(this.map(function (x, i) { return i; })); });
  def(AP, 'values', AP[IT]);
  def(AP, 'entries', function () { return arrIter.call(this.map(function (x, i) { return [i, x]; })); });
  var SP = String.prototype;
  def(SP, 'includes', function (s, i) { return this.indexOf(s, i || 0) >= 0; });
  def(SP, 'startsWith', function (s, i) { i = i || 0; return this.substr(i, s.length) == s; });
  def(SP, 'endsWith', function (s, e) { e = e == null ? this.length : e; return this.slice(Math.max(0, e - s.length), e) == s; });
  def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++) o += this; return o; });
  def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f) s = f.slice(0, n - s.length) + s; return s; });
  def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f) s += f.slice(0, n - s.length); return s; });
  def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
  def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
  def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
  def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
  def(SP, 'codePointAt', SP.charCodeAt);
  def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
  def(Number, 'isNaN', function (x) { return x !== x; });
  def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
  def(Number, 'EPSILON', Math.pow(2, -52));
  def(Number, 'parseFloat', parseFloat); def(Number, 'parseInt', parseInt);
  def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
  def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
  def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
  def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
  def(Math, 'log1p', function (x) { return Math.log(1 + x); });
  def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
  def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
  def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++) s += arguments[i] * arguments[i]; return Math.sqrt(s); });
  def(Math, 'tanh', function (x) { if (x > 20) return 1; if (x < -20) return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
  def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
  def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
  def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
  def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
  def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) { var s = arguments[i]; if (s) for (var k in s) if (O.prototype.hasOwnProperty.call(s, k)) t[k] = s[k]; } return t; });
  def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
  def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
  def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
  def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });

  // ---- typed arrays: the array methods they got later
  each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
    var C = W[n]; if (!C) return; var P = C.prototype;
    def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
    def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++) o[i] = f.call(t, this[i], i, this); return o; });
    def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
    each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
    def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
    def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
    def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
  });
  if (W.ArrayBuffer) def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });

  // ---- DOM
  var EP = W.Element && Element.prototype;
  def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
  def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode) if (e.matches(s)) return e; return null; });
  def(EP, 'remove', function () { if (this.parentNode) this.parentNode.removeChild(this); });
  def(EP, 'toggleAttribute', function (n, f) { if (f === void 0) f = !this.hasAttribute(n); if (f) this.setAttribute(n, ''); else this.removeAttribute(n); return f; });
  function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
  def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
  def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
  def(EP, 'replaceWith', function () { if (this.parentNode) this.parentNode.replaceChild(nodes(arguments), this); });
  def(EP, 'before', function () { if (this.parentNode) this.parentNode.insertBefore(nodes(arguments), this); });
  def(EP, 'after', function () { if (this.parentNode) this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
  def(EP, 'replaceChildren', function () { while (this.firstChild) this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
  def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') { if (x.left != null) this.scrollLeft = x.left; if (x.top != null) this.scrollTop = x.top; } else { this.scrollLeft = x; this.scrollTop = y; } });
  def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') { this.scrollLeft += x.left || 0; this.scrollTop += x.top || 0; } else { this.scrollLeft += x; this.scrollTop += y; } });
  if (W.NodeList) def(NodeList.prototype, 'forEach', AP.forEach);
  if (W.DOMTokenList) def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a)) return false; this.remove(a); this.add(b); return true; });
  if (EP && D.documentElement.getBoundingClientRect().x == null) { var rect = EP.getBoundingClientRect; EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null) return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; }; }
  if (!('scrollBehavior' in D.documentElement.style)) { var wst = W.scrollTo; W.scrollTo = function (x, y) { if (x && typeof x == 'object') return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); }; }
  if (!W.requestAnimationFrame) { W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); }; W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout; }
  if (!W.performance) W.performance = {}; def(W.performance, 'now', function () { return Date.now(); });
  if (!('scrollingElement' in D)) def(D, 'scrollingElement', D.documentElement);
  if (W.HTMLCanvasElement) def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++) a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
  if (W.CanvasRenderingContext2D) def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });

  // ---- style names that need -webkit- on old browsers (el.style.transform = ...)
  var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
  each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
    var w = 'webkit' + n[0].toUpperCase() + n.slice(1); if (n in probe || !(w in probe)) return;
    try { O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true }); } catch (e) {}
  });
  if (CS) {
    var sp = CS.setProperty, gp = CS.getPropertyValue;
    var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
    // CSS variables: old browsers have none. Page colours come from the theme rules (window.__CSSV) or from setProperty on <html>/<body>.
    var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
    var DYN = {};
    var look = function (el, name) {
      if (DYN[name] != null) return DYN[name];
      var v = null; each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html'))) v = d[1][name]; });
      return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
    };
    var restyle = function () {
      var st = D.getElementById('__dynvars'); if (!st) { st = D.createElement('style'); st.id = '__dynvars'; (D.head || D.documentElement).appendChild(st); }
      var css = ''; each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
      st.textContent = css;
    };
    if (!VARS) {
      CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') { if (D.body && (this === D.body.style || this === D.documentElement.style)) { DYN[n] = String(v); restyle(); } return; } return sp.call(this, hyph(n), v, p); };
      CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') { delete DYN[n]; restyle(); return ''; } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
      CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--') return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
      var gcs = W.getComputedStyle; W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try { s.__el = el; } catch (e) {} return s; };
      if (W.MutationObserver) D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
    }
  }

  // ---- aspect-ratio (square pads, round wheels): old browsers get the height set from the width
  if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
    var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w) el.style.height = (w / a[1]) + 'px'; }); }); };
    var arSoon = function () { if (!arBusy) { arBusy = 1; (W.requestAnimationFrame || setTimeout)(arFix); } };
    W.addEventListener('resize', arSoon); W.addEventListener('orientationchange', arSoon); W.addEventListener('load', arSoon);
    D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver) new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
  }

  // ---- equal grid columns made of flex (window.__GF): a grid makes a column wider when a word does not fit, so do that here
  if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
    var gfBusy = 0, gfFix = function () {
      gfBusy = 0;
      each(W.__GF, function (g) {
        if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches)) return;
        var N = g[2].length, gap = g[3];
        each(D.querySelectorAll(g[0]), function (box) {
          var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
          each(kids, function (k) { if (k.__gfw) { k.style.width = ''; k.__gfw = 0; } });
          var need = [], any = false, i;
          for (i = 0; i < N; i++) need[i] = 0;
          each(kids, function (k, j) { if (!k.offsetWidth) return; var over = k.scrollWidth - k.clientWidth; if (over > 1) { any = true; need[j % N] = Math.max(need[j % N], k.offsetWidth + over); } });
          if (!any) return;
          var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
          while (again) {
            again = false; var left = avail, fr = 0;
            for (i = 0; i < N; i++) if (fixed[i]) left -= need[i]; else fr += g[2][i];
            for (i = 0; i < N; i++) if (!fixed[i]) { w[i] = left * g[2][i] / fr; if (need[i] > w[i]) { fixed[i] = true; again = true; } } else w[i] = need[i];
          }
          each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
        });
      });
    };
    var gfSoon = function () { if (!gfBusy) { gfBusy = 1; (W.requestAnimationFrame || setTimeout)(gfFix); } };
    W.addEventListener('resize', gfSoon); W.addEventListener('orientationchange', gfSoon); W.addEventListener('load', gfSoon);
    D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver) new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
  }

  // ---- addEventListener(type, f, {passive, once, capture}) on browsers that only know a true/false third argument
  var opts = false; try { var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } }); W.addEventListener('x', null, o); W.removeEventListener('x', null, o); } catch (e) {}
  var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
  var PTR = /^(pointer|gotpointer|lostpointer)/;
  each(targets, function (P) {
    if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener')) return;
    var add = P.addEventListener, rem = P.removeEventListener;
    P.addEventListener = function (t, f, o) {
      if (PTR.test(t) && f) this.__pl = 1;
      if (opts || typeof o != 'object' || !o) return add.call(this, t, f, o);
      var g = f; if (o.once && f) { var self = this; g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); }; f.__once = g; }
      return add.call(this, t, g, !!o.capture);
    };
    P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
  });

  // ---- keys: e.key and e.code from the key number old browsers give
  if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
    var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
    var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
    O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
      var c = this.keyCode || this.which;
      if (this.type == 'keypress') return c == 13 ? 'Enter' : String.fromCharCode(c);
      if (this.shiftKey && SHIFTED[c]) return SHIFTED[c];
      if (c >= 65 && c <= 90) { var l = String.fromCharCode(c); return this.shiftKey ? l : l.toLowerCase(); }
      if (c >= 48 && c <= 57) return String.fromCharCode(c);
      if (c >= 96 && c <= 105) return String.fromCharCode(c - 48);
      if (c >= 112 && c <= 123) return 'F' + (c - 111);
      return NAMES[c] || 'Unidentified';
    } });
    O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
      var c = this.keyCode || this.which;
      if (c >= 65 && c <= 90) return 'Key' + String.fromCharCode(c);
      if (c >= 48 && c <= 57) return 'Digit' + (c - 48);
      if (c >= 96 && c <= 105) return 'Numpad' + (c - 96);
      return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
    } });
  }

  // ---- fetch, on top of XMLHttpRequest
  if (W.AbortController == null) {
    W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () {} }; this.abort = function () { if (s.aborted) return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort) s.onabort(); }; };
  }
  if (!W.fetch) {
    var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192) s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try { return decodeURIComponent(escape(s)); } catch (e) { return s; } };
    W.fetch = function (url, o) {
      o = o || {};
      return new Promise(function (res, rej) {
        var x = new XMLHttpRequest(); x.open(o.method || 'GET', String(url), true); x.responseType = 'arraybuffer';
        var h = o.headers || {}; if (h.forEach && !(h instanceof Array)) h.forEach(function (v, k) { x.setRequestHeader(k, v); }); else for (var k in h) x.setRequestHeader(k, h[k]);
        if (o.signal) { if (o.signal.aborted) return rej(new Error('AbortError')); o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); }); }
        x.onload = function () {
          var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
          res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
            headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
            arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
            json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
        };
        x.onerror = function () { rej(new TypeError('Failed to fetch')); }; x.ontimeout = x.onerror;
        var b = o.body; x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
      });
    };
  }

  // ---- sound on old tablets: it stays locked (the clock does not move) until a sound starts inside a tap, so one silent
  // sample is played on every tap until it runs; and the panel is told whether it runs
  if (oldOne) {
    var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
    if (!RealAC) tell('no Web Audio in this browser');
    else {
      // old Web Audio: start()/stop() need a time (0 = now), very old ones call them noteOn/noteOff
      var fixNode = function (n) {
        var P = n && O.getPrototypeOf(n); if (!P || P.__fixed) return; P.__fixed = 1;
        each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
          var f = P[k[0]] || P[k[1]]; if (!f) return;
          P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
        });
      };
      var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try { fixNode(c.createOscillator()); fixNode(c.createBufferSource()); } catch (e) { tell('sound nodes: ' + e.message); } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
      Wrap.prototype = RealAC.prototype;
      var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un) return; try { var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource(); s.buffer = b; s.connect(c.destination); (s.start || s.noteOn).call(s, 0); c.__un = 1; if (c.resume) c.resume(); } catch (e) { tell('sound unlock: ' + e.message); } }); };
      D.addEventListener('touchend', unlock, true); D.addEventListener('click', unlock, true); D.addEventListener('touchstart', unlock, true);
      if (W.webkitAudioContext) W.webkitAudioContext = Wrap;
      if (W.AudioContext) W.AudioContext = Wrap;
    }
  }

  // ---- sound: old Chrome calls it webkitAudioContext and decodeAudioData had no promise
  if (!W.AudioContext && W.webkitAudioContext) {
    W.AudioContext = W.webkitAudioContext; var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
    AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok) ok(x); res(x); }, function (e) { if (no) no(e); rej(e || new Error('decode failed')); }); }); };
    def(AC, 'createGain', AC.createGainNode); def(AC, 'createDelay', AC.createDelayNode);
    def(AC, 'resume', function () { return Promise.resolve(); }); def(AC, 'suspend', function () { return Promise.resolve(); }); def(AC, 'close', function () { return Promise.resolve(); });
    if (!('state' in AC)) O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
    if (W.AudioBuffer) { def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); }); def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); }); }
  }

  // ---- pointer events, made from touch and mouse events (old browsers only have those)
  if (!W.PointerEvent) {
    var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
    // el.onpointerdown = f works like on a new browser
    each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
      if (!P) return;
      each(TYPES, function (t) {
        if (('on' + t) in P) return;
        O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
          var m = this.__on || (this.__on = {}); if (m[t]) this.removeEventListener(t, m[t].w); m[t] = null;
          if (typeof f == 'function') { var self = this, w = function (e) { var r = f.call(self, e); if (r === false) e.preventDefault(); return r; }; m[t] = { f: f, w: w }; this.addEventListener(t, w); }
        } });
      });
    });
    // a knob that drags badly on an old tablet: the first 3 drags on a slider are written down and told to the panel (/jserr)
    // while a drag is traced: how often the screen gets a new frame, and how much of the time goes to the page's own scripts
    var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
    if (oldOne && raf0) {
      var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try { return f.apply(this, arguments); } finally { if (FR) { var d = Date.now() - a; FR.js += d; if (d > FR.top) FR.top = d; } } }; };
      W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
      var st0 = W.setTimeout, si0 = W.setInterval;
      W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
      W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
    }
    var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode) if (n.getAttribute('role') == 'slider') return n; return null; };
    var trace = function (el) {
      var s = slider(el); if (!s || nTR >= 3 || TR) return; nTR++;
      if (raf0) { FR = { js: 0, top: 0, last: 0, gaps: [] }; var loop = function () { if (!FR) return; var n = Date.now(); if (FR.last) FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); }; raf0(loop); }
      var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
      TR = { ev: function (type, id, kind, src, ms, target) {
          var now = Date.now() - at; kinds[kind] = 1; ids[id] = 1;
          if (type == 'pointerdown') downs++;
          if (type == 'pointermove') { if (last) gaps.push(now - last); last = now; hand.push(ms); if (y0 == null) y0 = src.clientY; y1 = src.clientY; vals.push(s.getAttribute('aria-valuenow')); }
          if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type)) seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
          if (type == 'pointerup' || type == 'pointercancel') done(type);
        }, raw: function () { raw++; } };
      var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
      var done = function (how) { if (!TR) return; TR = null; clearTimeout(tm); var fr = FR; FR = null; var took = Date.now() - at;
        tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
          ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
          (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
          ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' ')); };
      var tm = setTimeout(function () { done('3 s'); }, 3000);
    };
    if (oldOne) { D.addEventListener('touchmove', function () { if (TR) TR.raw(); }, true); D.addEventListener('mousemove', function () { if (TR) TR.raw(); }, true); }
    var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
    var fire = function (type, target, src, id, kind, button, buttons) {
      if (!target) return true;
      var e = D.createEvent('Event'); e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
      var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
      var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
        clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
        shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
      for (var k in p) try { O.defineProperty(e, k, { value: p[k], configurable: true }); } catch (x) { e[k] = p[k]; }
      if (!TR) return target.dispatchEvent(e);
      var t0 = Date.now(), ok = target.dispatchEvent(e); TR.ev(type, id, kind, src, Date.now() - t0, target); return ok;
    };
    var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) { if (old) fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0); if (el) fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0); } };
    def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1) setCap(id, this); });
    def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this) setCap(id, null); });
    def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
    // which elements stop the page from scrolling under a finger: touch-action:none in the page CSS (window.__TA), or anything listening for pointers
    var grabs = function (el) {
      for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
        if (n === D.documentElement || n === D.body) break;
        if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; }))) return true;
        for (var i = 0; i < (W.__TA || []).length; i++) if (n.matches(W.__TA[i])) return true;
      }
      return false;
    };
    var noTouch = function (el) {
      for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
        if (n === D.documentElement || n === D.body) break;
        if (n.getAttribute('role') == 'slider') return true;
        for (var i = 0; i < (W.__TA || []).length; i++) if (n.matches(W.__TA[i])) return true;
      }
      return false;
    };
    var tid = function (t) { return 2 + t.identifier; }, moved = {};
    D.addEventListener('touchstart', function (ev) {
      lastTouch = Date.now();
      each(ev.changedTouches, function (t) {
        var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
        if (PRIMARY == null) PRIMARY = id;
        downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) }; cap[id] = el; moved[id] = 0;
        fire('pointerover', el, t, id, 'touch', 0, 1); fire('pointerenter', el, t, id, 'touch', 0, 1);
        trace(el); fire('pointerdown', el, t, id, 'touch', 0, 1);
        if (noTouch(el) && ev.cancelable) ev.preventDefault();   // old Chrome would turn a held finger into a long press and cancel the drag
      });
    }, { passive: false, capture: true });
    D.addEventListener('touchmove', function (ev) {
      lastTouch = Date.now(); var stop = false;
      each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d) return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10) moved[id] = 1; if (d.grab) stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
      if (stop && ev.cancelable) ev.preventDefault();
    }, { passive: false, capture: true });
    var end = function (ev) {
      lastTouch = Date.now(); var cancel = ev.type == 'touchcancel';
      each(ev.changedTouches, function (t) {
        var id = tid(t), d = downAt[id]; if (!d) return; var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
        fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
        if (cap[id] && cap[id] !== d.t) fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
        fire('pointerout', el, t, id, 'touch', -1, 0); fire('pointerleave', el, t, id, 'touch', -1, 0);
        // a quick tap: click now instead of 300 ms later (old Chrome waits that long to see if it is a double tap)
        if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
          ev.preventDefault(); var c = D.createEvent('MouseEvents'); c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null); d.t.dispatchEvent(c);
        }
        delete cap[id]; delete downAt[id]; delete moved[id]; if (PRIMARY === id) PRIMARY = null;
      });
    };
    D.addEventListener('touchend', end, true); D.addEventListener('touchcancel', end, true);
    // mouse: one pointer, id 1. Old Chrome also sends pretend mouse events after a touch: those are skipped
    var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
    var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
    D.addEventListener('mousedown', function (e) { if (ghost()) return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1]) cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
    D.addEventListener('mousemove', function (e) { if (ghost()) return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
    D.addEventListener('mouseup', function (e) { if (ghost()) return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) { var c = cap[1]; cap[1] = null; fire('lostpointercapture', c, e, 1, 'mouse', -1, 0); } }, true);
    D.addEventListener('mouseover', function (e) { if (ghost()) return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
    D.addEventListener('mouseout', function (e) { if (ghost()) return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
    W.PointerEvent = function PointerEvent() {};
    W.__pointerShim = true;
  }
})();
