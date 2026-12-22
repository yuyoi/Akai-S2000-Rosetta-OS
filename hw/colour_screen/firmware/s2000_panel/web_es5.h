// Every panel page as the panel serves it: made by web/oldweb.js from the page sources (page.h, knobs.h, space.h, sounds.h,
// fwupdate.h, rs.h, page_303.html, page_drums.html, page_scope.html, page_mods.html, page_analog.html). Change those, not this. It runs on old browsers too.
#pragma once
static const char WEB_PAGE[] PROGMEM = R"WPAGE(<!doctype html><html lang=en><meta charset=utf-8><script>window.__CSSV=[["body",{"--case":"#cbc6b8","--edge":"#a9a493","--ink":"#33322e","--soft":"#6d695d","--bad":"#b3301a","--key":"#e6e2d6","--keyink":"var(--ink)","--pad":"#45474b","--padink":"#b9b7ae","--hot":"#e4572e","--rec":"#c22d12","--play":"#1d7a48","--case-bg":"var(--case)","--key-bg":"var(--key)","--tray-bg":"#b7b2a3","--pad-bg":"linear-gradient(#505257,var(--pad) 40%,#3a3c40)","--glass-bg":"#2b2a27","--soft-bg":"#54524c","--wheel-bg":"radial-gradient(circle at 50% 42%,#f0ede3,#d8d3c5 62%,#b9b4a4 64%,#8f8a7b 70%,#b3ae9e 71%)","--dent-bg":"radial-gradient(circle at 50% 70%,#d9d4c6,#a29d8d)","--xy-bg":"#36383c","--lcd":"#b9c49a","--lcd-off":"#b0bb91","--lcd-on":"#1f2a1c"}],["body[data-theme=RAINBOW]",{"--lcd":"#080c10","--lcd-off":"#101820","--lcd-on":"rainbow"}],["body[data-theme=AMBER]",{"--rec":"#ff6b52","--play":"#4fe08a","--case":"#1d1813","--edge":"#0c0a07","--ink":"#ffc46b","--soft":"#a98352","--bad":"#ff7a5c","--key":"#352a1e","--pad":"#2b231a","--padink":"#d79b4a","--hot":"#c96a00","--tray-bg":"#120f0b","--pad-bg":"linear-gradient(#3b3023,var(--pad) 40%,#211a12)","--glass-bg":"#0c0a07","--soft-bg":"#352a1e","--wheel-bg":"radial-gradient(circle at 50% 42%,#4a3b29,#33281b 62%,#1c150d 64%,#0c0906 70%,#2a2117 71%)","--dent-bg":"radial-gradient(circle at 50% 70%,#5a4731,#241b11)","--xy-bg":"#15110c","--lcd":"#120a00","--lcd-off":"#1f1300","--lcd-on":"#ffa726"}],["body[data-theme=ICE]",{"--case":"#c9d5de","--edge":"#93a5b3","--ink":"#1d3142","--soft":"#557083","--key":"#eaf2f7","--pad":"#2d4a63","--padink":"#b9d5e8","--hot":"#1677c9","--tray-bg":"#a9bac7","--pad-bg":"linear-gradient(#3d5f7c,var(--pad) 40%,#233c52)","--glass-bg":"#14222e","--soft-bg":"#34506a","--wheel-bg":"radial-gradient(circle at 50% 42%,#f7fbfd,#dbe7ef 62%,#a9bac7 64%,#7c91a1 70%,#b4c4cf 71%)","--dent-bg":"radial-gradient(circle at 50% 70%,#e3edf3,#93a5b3)","--xy-bg":"#1f3547","--lcd":"#0b2d8f","--lcd-off":"#1438a0","--lcd-on":"#f2f8ff"}],["body[data-theme=SUNSET]",{"--rec":"#ff6b52","--play":"#4fe08a","--case":"#24103f","--edge":"#12061f","--ink":"#ffd9f0","--soft":"#b08ad0","--bad":"#ff8a7a","--key":"#45206b","--pad":"#331654","--padink":"#7de3f4","--hot":"#e0407f","--case-bg":"linear-gradient(#180a35,#4a1468 55%,#8f2468) fixed","--tray-bg":"#1a0a30","--pad-bg":"linear-gradient(#4a2474,var(--pad) 40%,#260f40)","--glass-bg":"#0f0620","--soft-bg":"#45206b","--wheel-bg":"radial-gradient(circle at 50% 42%,#ffc94d,#ff7a59 45%,#d63384 62%,#3a1560 64%,#1b0833 70%,#5a2488 71%)","--dent-bg":"radial-gradient(circle at 50% 70%,#ffd98a,#c43a78)","--xy-bg":"#1a0a30","--lcd":"#0d0428","--lcd-off":"#1b0c3c","--lcd-on":"#ff9a5a"}],["body[data-theme=GREEN]",{"--rec":"#ff6b52","--play":"#4fe08a","--case":"#0e1510","--edge":"#050806","--ink":"#8dfc9c","--soft":"#58a065","--bad":"#ff8a6b","--key":"#1b2a1f","--pad":"#162219","--padink":"#63c974","--hot":"#17803a","--tray-bg":"#070b08","--pad-bg":"linear-gradient(#22352a,var(--pad) 40%,#101912)","--glass-bg":"#050806","--soft-bg":"#1b2a1f","--wheel-bg":"radial-gradient(circle at 50% 42%,#2a4232,#1c2d22 62%,#0d1610 64%,#050806 70%,#1a281e 71%)","--dent-bg":"radial-gradient(circle at 50% 70%,#34523e,#101912)","--xy-bg":"#0a100c","--lcd":"#020a03","--lcd-off":"#081407","--lcd-on":"#3dff5a"}],["body[data-theme=STEEL]",{"--case":"#8f969c","--edge":"#4b5156","--ink":"#14181b","--soft":"#343b40","--bad":"#7c1405","--key":"#c3c9ce","--pad":"#2b2f33","--padink":"#c8ced3","--hot":"#c2410c","--case-bg":"repeating-linear-gradient(90deg,rgba(255,255,255,0.067) 0 1px,rgba(0,0,0,0) 1px 3px),linear-gradient(115deg,#a7aeb4,#7f868c 30%,#b4bbc0 52%,#858c92 75%,#a1a8ae) fixed","--key-bg":"linear-gradient(#e3e7ea,#b2b9be 48%,#9ba2a8 52%,#c6ccd0)","--tray-bg":"linear-gradient(#3f4549,#5d6469)","--pad-bg":"linear-gradient(160deg,#4c5257,var(--pad) 45%,#1d2023)","--glass-bg":"linear-gradient(#1a1d20,#2b2f33)","--soft-bg":"linear-gradient(#5d6469,#3a3f44)","--wheel-bg":"radial-gradient(circle,rgba(0,0,0,0) 61%,#4b5156 64%,#23272a 70%,#8f969c 71%),conic-gradient(#eef1f3,#8d949a 12%,#dfe3e6 25%,#7f868c 38%,#eef1f3 50%,#8d949a 62%,#dfe3e6 75%,#7f868c 88%,#eef1f3)","--dent-bg":"radial-gradient(circle at 50% 70%,#dfe3e6,#767d83)","--xy-bg":"#23272a","--lcd":"#0b0e10","--lcd-off":"#171b1e","--lcd-on":"#d8dee3"}],["body[data-theme=PURPLE]",{"--hot":"#6b4be8","--lcd":"#070612","--lcd-off":"#110f22","--lcd-on":"#8f45ff,#6450ff,#4a74ff,#6450ff,#9a45ff,#d05cff"}]];window.__CSSR=[["#col i",[["display","block"],["height","8px"],["border-radius","4px"],["margin","0 10px 5px"],["background","var(--mix,#fff)"]]]];window.__TA=["#lcd","button,select","#pads","#wheel","#xy"];window.__AR=[[".p",1],["#wheel",1],["#xy",1]];window.__GF=[["#tabs","",[1,1,1,1],8],["#pads","",[1,1,1,1],9],[".r6","",[1,1,1,1,1.4,1.4,1.5],6],[".r4","",[1,1,1,1],8],[".r5","",[1,1,1,1,1],8],[".r2","",[1,1],8],[".r3","",[1.2,1,1],8],["#deck","",[1,1],14]];(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#cbc6b8">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000</title>
<style>.off #pads,.off #xy{opacity:.4}
*{box-sizing:border-box;-webkit-user-select:none;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
body{--case:#cbc6b8;--edge:#a9a493;--ink:#33322e;--soft:#6d695d;--bad:#b3301a;--key:#e6e2d6;--keyink:var(--ink);--pad:#45474b;--padink:#b9b7ae;--hot:#e4572e;--rec:#c22d12;--play:#1d7a48;--case-bg:var(--case);--key-bg:var(--key);--tray-bg:#b7b2a3;--pad-bg:linear-gradient(#505257,var(--pad) 40%,#3a3c40);--glass-bg:#2b2a27;--soft-bg:#54524c;--wheel-bg:radial-gradient(circle at 50% 42%,#f0ede3,#d8d3c5 62%,#b9b4a4 64%,#8f8a7b 70%,#b3ae9e 71%);--dent-bg:radial-gradient(circle at 50% 70%,#d9d4c6,#a29d8d);--xy-bg:#36383c;--lcd:#b9c49a;--lcd-off:#b0bb91;--lcd-on:#1f2a1c}
body[data-theme=RAINBOW]{--lcd:#080c10;--lcd-off:#101820;--lcd-on:rainbow}
body[data-theme=AMBER]{--rec:#ff6b52;--play:#4fe08a;--case:#1d1813;--edge:#0c0a07;--ink:#ffc46b;--soft:#a98352;--bad:#ff7a5c;--key:#352a1e;--pad:#2b231a;--padink:#d79b4a;--hot:#c96a00;--tray-bg:#120f0b;--pad-bg:linear-gradient(#3b3023,var(--pad) 40%,#211a12);--glass-bg:#0c0a07;--soft-bg:#352a1e;--wheel-bg:radial-gradient(circle at 50% 42%,#4a3b29,#33281b 62%,#1c150d 64%,#0c0906 70%,#2a2117 71%);--dent-bg:radial-gradient(circle at 50% 70%,#5a4731,#241b11);--xy-bg:#15110c;--lcd:#120a00;--lcd-off:#1f1300;--lcd-on:#ffa726}
body[data-theme=ICE]{--case:#c9d5de;--edge:#93a5b3;--ink:#1d3142;--soft:#557083;--key:#eaf2f7;--pad:#2d4a63;--padink:#b9d5e8;--hot:#1677c9;--tray-bg:#a9bac7;--pad-bg:linear-gradient(#3d5f7c,var(--pad) 40%,#233c52);--glass-bg:#14222e;--soft-bg:#34506a;--wheel-bg:radial-gradient(circle at 50% 42%,#f7fbfd,#dbe7ef 62%,#a9bac7 64%,#7c91a1 70%,#b4c4cf 71%);--dent-bg:radial-gradient(circle at 50% 70%,#e3edf3,#93a5b3);--xy-bg:#1f3547;--lcd:#0b2d8f;--lcd-off:#1438a0;--lcd-on:#f2f8ff}
body[data-theme=SUNSET]{--rec:#ff6b52;--play:#4fe08a;--case:#24103f;--edge:#12061f;--ink:#ffd9f0;--soft:#b08ad0;--bad:#ff8a7a;--key:#45206b;--pad:#331654;--padink:#7de3f4;--hot:#e0407f;--case-bg:linear-gradient(#180a35,#4a1468 55%,#8f2468) fixed;--tray-bg:#1a0a30;--pad-bg:linear-gradient(#4a2474,var(--pad) 40%,#260f40);--glass-bg:#0f0620;--soft-bg:#45206b;--wheel-bg:radial-gradient(circle at 50% 42%,#ffc94d,#ff7a59 45%,#d63384 62%,#3a1560 64%,#1b0833 70%,#5a2488 71%);--dent-bg:radial-gradient(circle at 50% 70%,#ffd98a,#c43a78);--xy-bg:#1a0a30;--lcd:#0d0428;--lcd-off:#1b0c3c;--lcd-on:#ff9a5a}
body[data-theme=GREEN]{--rec:#ff6b52;--play:#4fe08a;--case:#0e1510;--edge:#050806;--ink:#8dfc9c;--soft:#58a065;--bad:#ff8a6b;--key:#1b2a1f;--pad:#162219;--padink:#63c974;--hot:#17803a;--tray-bg:#070b08;--pad-bg:linear-gradient(#22352a,var(--pad) 40%,#101912);--glass-bg:#050806;--soft-bg:#1b2a1f;--wheel-bg:radial-gradient(circle at 50% 42%,#2a4232,#1c2d22 62%,#0d1610 64%,#050806 70%,#1a281e 71%);--dent-bg:radial-gradient(circle at 50% 70%,#34523e,#101912);--xy-bg:#0a100c;--lcd:#020a03;--lcd-off:#081407;--lcd-on:#3dff5a}
body[data-theme=STEEL]{--case:#8f969c;--edge:#4b5156;--ink:#14181b;--soft:#343b40;--bad:#7c1405;--key:#c3c9ce;--pad:#2b2f33;--padink:#c8ced3;--hot:#c2410c;--case-bg:repeating-linear-gradient(90deg,rgba(255,255,255,0.067) 0 1px,rgba(0,0,0,0) 1px 3px),linear-gradient(115deg,#a7aeb4,#7f868c 30%,#b4bbc0 52%,#858c92 75%,#a1a8ae) fixed;--key-bg:linear-gradient(#e3e7ea,#b2b9be 48%,#9ba2a8 52%,#c6ccd0);--tray-bg:linear-gradient(#3f4549,#5d6469);--pad-bg:linear-gradient(160deg,#4c5257,var(--pad) 45%,#1d2023);--glass-bg:linear-gradient(#1a1d20,#2b2f33);--soft-bg:linear-gradient(#5d6469,#3a3f44);--wheel-bg:radial-gradient(circle,rgba(0,0,0,0) 61%,#4b5156 64%,#23272a 70%,#8f969c 71%),conic-gradient(#eef1f3,#8d949a 12%,#dfe3e6 25%,#7f868c 38%,#eef1f3 50%,#8d949a 62%,#dfe3e6 75%,#7f868c 88%,#eef1f3);--dent-bg:radial-gradient(circle at 50% 70%,#dfe3e6,#767d83);--xy-bg:#23272a;--lcd:#0b0e10;--lcd-off:#171b1e;--lcd-on:#d8dee3}
body[data-theme=PURPLE]{--hot:#6b4be8;--lcd:#070612;--lcd-off:#110f22;--lcd-on:#8f45ff,#6450ff,#4a74ff,#6450ff,#9a45ff,#d05cff}
html,body{height:100%;touch-action:pan-y}
body{margin:0;background:var(--case-bg);color:var(--ink);font:600 12px/1.2 "Helvetica Neue",Arial,sans-serif;overscroll-behavior:none;display:flex;justify-content:center}
#box{width:100%;max-width:1060px;padding:10px 12px 12px;padding:max(10px,env(safe-area-inset-top)) 12px 12px;display:grid;gap:12px;align-content:start}
header{display:flex;align-items:baseline;gap:8px}
header b{font-size:19px;letter-spacing:-.4px;font-weight:800}
header i{font-weight:500;font-size:13px;color:var(--soft);font-style:normal}
#st{margin-left:auto;font-weight:500;color:var(--soft);text-align:right}
#st.bad{color:var(--bad)}
#glass{background:var(--glass-bg);border-radius:8px;padding:10px 10px 0;box-shadow:inset 0 2px 5px rgba(0,0,0,0.533)}
#lcd{width:100%;display:block;border-radius:3px;touch-action:none}
#soft{display:flex;justify-content:space-between;padding:8px 0 10px}
#col i{display:block;height:8px;border-radius:4px;margin:0 10px 5px;background:var(--mix,#fff)}
#soft button{width:31%;background:var(--soft-bg);color:#eee9db;box-shadow:0 2px 0 #1a1917;padding:9px 0}
button,select{font:inherit;color:var(--keyink);border:0;border-radius:5px;background:var(--key-bg);box-shadow:0 2px 0 var(--edge),0 3px 5px rgba(0,0,0,0.2);padding:11px 4px;touch-action:none;min-height:40px}
button.d,button:active{-webkit-transform:translateY(2px);transform:translateY(2px);box-shadow:0 0 0 var(--edge)}
button.l{background:var(--hot);color:#fff}
#glass,#pads{background-size:cover}
option{background:var(--key);color:var(--keyink)}
button:focus-visible,select:focus-visible{outline:2px solid #2258c7;outline-offset:2px}
#tabs{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
#rsb.bar{display:flex;align-items:center;justify-content:center;gap:5px;color:var(--rec,#d23b2e);padding:11px 2px}
#rsb.bar .led{width:9px;height:9px;border-radius:50%;background:var(--rec,#d23b2e);flex:none}
#rsb.bar.on{background:#d23b2e;color:#fff}
#rsb.bar.on .led{background:#fff;border-radius:2px}
#tabs .l{background:var(--ink);color:var(--key)}
#pads{display:grid;grid-template-columns:repeat(4,1fr);gap:9px;touch-action:none;background:var(--tray-bg);padding:10px;border-radius:10px;box-shadow:inset 0 1px 4px rgba(0,0,0,0.333)}
.p{aspect-ratio:1;border-radius:7px;background:var(--pad-bg);box-shadow:0 3px 0 rgba(0,0,0,0.6),0 5px 7px rgba(0,0,0,0.333),inset 0 1px 0 rgba(255,255,255,0.2);color:var(--padink);display:flex;flex-direction:column;justify-content:space-between;padding:7px;font-size:11px}
.p span{pointer-events:none}
.p span+span{align-self:end;font-weight:500;opacity:.8}
.p.on{-webkit-transform:translateY(2px);transform:translateY(2px);color:#1b1b1b}
.p.on span+span{color:#1b1b1b}
.row{display:grid;gap:8px;margin-bottom:10px}
.r6{gap:6px;grid-template-columns:repeat(4,1fr) 1.4fr 1.4fr 1.5fr}
.r6 button{padding:11px 2px}
.r4{grid-template-columns:repeat(4,1fr);gap:8px}
.r5{grid-template-columns:repeat(5,1fr);gap:8px}
.r2{grid-template-columns:1fr 1fr;gap:8px}
.r3{grid-template-columns:1.2fr 1fr 1fr;gap:8px}
#xfx{grid-template-columns:1fr 92px;gap:8px}
[data-k="29"]{color:var(--rec)!important}
[data-k="24"]{color:var(--play)!important}
#snd{background:var(--hot)!important;color:#fff!important}
#deck{display:grid;grid-template-columns:1fr 1fr;gap:14px;align-items:center;margin-bottom:14px}
#wheel{position:relative;width:100%;max-width:190px;aspect-ratio:1;border-radius:50%;margin:auto;touch-action:none;cursor:grab;background:var(--wheel-bg);box-shadow:0 5px 10px rgba(0,0,0,0.333)}
#dent{position:absolute;top:0;right:0;bottom:0;left:0;pointer-events:none}
#dent:after{content:"";position:absolute;left:50%;top:15%;width:21%;height:21%;margin-left:-10.5%;border-radius:50%;background:var(--dent-bg);box-shadow:inset 0 2px 4px rgba(0,0,0,0.4)}
#nav{display:grid;gap:8px}
#nav .r2{margin:0}
#xy{position:relative;aspect-ratio:1;border-radius:8px;background:linear-gradient(rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,linear-gradient(90deg,rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,var(--xy-bg);touch-action:none;overflow:hidden;margin-bottom:10px;box-shadow:inset 0 2px 6px rgba(0,0,0,0.533)}
#dot{position:absolute;width:38px;height:38px;margin:-19px;border-radius:50%;background:var(--hot);left:50%;top:50%;pointer-events:none;box-shadow:0 0 16px var(--hot)}
.ax{position:absolute;color:#c9c6bb;pointer-events:none}
small{display:block;color:var(--soft);font-weight:500;margin:0 0 5px}
#show{margin:0}
section{display:none}
body[data-t=pads] #A,body[data-t=keys] #B,body[data-t=xy] #C{display:block}
@media(min-width:860px){#box{grid-template-columns:1fr 1fr;column-gap:26px}
header{grid-column:1/3}
#glass{grid-column:1}
#tabs{grid-column:1;grid-template-columns:1fr 1fr 1fr}
#tabs [data-t=pads]{display:none}
#A{display:block!important;grid-column:2;grid-row:2/6}
#B,#C,#show{grid-column:1}
body[data-t=pads] #B{display:block}
body[data-t=pads] #tabs [data-t=keys]{background:var(--ink);color:var(--key)}}
@media(max-width:859px) and (orientation:landscape){#box{grid-template-columns:1fr 1fr}
header{display:none}
#tabs{grid-column:1}
#glass{grid-column:1}
#show{grid-column:1;grid-row:3}
section{grid-column:2;grid-row:1/5}
#pads{width:100%;width:min(100%,calc(100vh - 80px))}}
@supports not (display:grid){@media(min-width:860px){#box{position:relative}
#box>*{width:calc(50% - 13px)}
#box>header{width:auto}
#A{position:absolute;right:12px;top:45px;width:calc(50% - 25px);margin-top:0!important}
#tabs{display:flex}
#tabs>*{-webkit-flex:1!important;flex:1!important;width:auto!important;margin:0 0 0 8px!important}
#tabs>:nth-child(2){margin-left:0!important}
#tabs [data-t=pads]{display:none}}
@media(max-width:859px) and (orientation:landscape){#box{position:relative}
#box>*{width:calc(50% - 6px)}
#box>section{position:absolute;right:12px;top:10px;width:calc(50% - 18px);margin-top:0!important}
#box>header+*{margin-top:0!important}
#pads{width:calc(100vh - 80px);max-width:100%}
#tabs{display:flex}
#tabs>*{-webkit-flex:1!important;flex:1!important;width:auto!important;margin:0 0 0 8px!important}
#tabs>:first-child{margin-left:0!important}}}
@supports not (--a:0){body{background:#cbc6b8;color:#33322e}
body[data-theme=AMBER]{background:#1d1813;color:#ffc46b}
body[data-theme=ICE]{background:#c9d5de;color:#1d3142}
body[data-theme=SUNSET]{background:linear-gradient(#180a35,#4a1468 55%,#8f2468) fixed;color:#ffd9f0}
body[data-theme=GREEN]{background:#0e1510;color:#8dfc9c}
body[data-theme=STEEL]{background:repeating-linear-gradient(90deg,rgba(255,255,255,0.067) 0 1px,rgba(0,0,0,0) 1px 3px),linear-gradient(115deg,#a7aeb4,#7f868c 30%,#b4bbc0 52%,#858c92 75%,#a1a8ae) fixed;color:#14181b}
header i{color:#6d695d}
body[data-theme=AMBER] header i{color:#a98352}
body[data-theme=ICE] header i{color:#557083}
body[data-theme=SUNSET] header i{color:#b08ad0}
body[data-theme=GREEN] header i{color:#58a065}
body[data-theme=STEEL] header i{color:#343b40}
#st{color:#6d695d}
body[data-theme=AMBER] #st{color:#a98352}
body[data-theme=ICE] #st{color:#557083}
body[data-theme=SUNSET] #st{color:#b08ad0}
body[data-theme=GREEN] #st{color:#58a065}
body[data-theme=STEEL] #st{color:#343b40}
#st.bad{color:#b3301a}
body[data-theme=AMBER] #st.bad{color:#ff7a5c}
body[data-theme=SUNSET] #st.bad{color:#ff8a7a}
body[data-theme=GREEN] #st.bad{color:#ff8a6b}
body[data-theme=STEEL] #st.bad{color:#7c1405}
#glass{background:#2b2a27}
body[data-theme=AMBER] #glass{background:#0c0a07}
body[data-theme=ICE] #glass{background:#14222e}
body[data-theme=SUNSET] #glass{background:#0f0620}
body[data-theme=GREEN] #glass{background:#050806}
body[data-theme=STEEL] #glass{background:linear-gradient(#1a1d20,#2b2f33)}
#col i{background:#fff}
#soft button{background:#54524c}
body[data-theme=AMBER] #soft button{background:#352a1e}
body[data-theme=ICE] #soft button{background:#34506a}
body[data-theme=SUNSET] #soft button{background:#45206b}
body[data-theme=GREEN] #soft button{background:#1b2a1f}
body[data-theme=STEEL] #soft button{background:linear-gradient(#5d6469,#3a3f44)}
button,select{color:#33322e;background:#e6e2d6;box-shadow:0 2px 0 #a9a493,0 3px 5px rgba(0,0,0,0.2)}
body[data-theme=AMBER] button,body[data-theme=AMBER] select{color:#ffc46b;background:#352a1e;box-shadow:0 2px 0 #0c0a07,0 3px 5px rgba(0,0,0,0.2)}
body[data-theme=ICE] button,body[data-theme=ICE] select{color:#1d3142;background:#eaf2f7;box-shadow:0 2px 0 #93a5b3,0 3px 5px rgba(0,0,0,0.2)}
body[data-theme=SUNSET] button,body[data-theme=SUNSET] select{color:#ffd9f0;background:#45206b;box-shadow:0 2px 0 #12061f,0 3px 5px rgba(0,0,0,0.2)}
body[data-theme=GREEN] button,body[data-theme=GREEN] select{color:#8dfc9c;background:#1b2a1f;box-shadow:0 2px 0 #050806,0 3px 5px rgba(0,0,0,0.2)}
body[data-theme=STEEL] button,body[data-theme=STEEL] select{color:#14181b;background:linear-gradient(#e3e7ea,#b2b9be 48%,#9ba2a8 52%,#c6ccd0);box-shadow:0 2px 0 #4b5156,0 3px 5px rgba(0,0,0,0.2)}
button.d,button:active{box-shadow:0 0 0 #a9a493}
body[data-theme=AMBER] button.d,body[data-theme=AMBER] button:active{box-shadow:0 0 0 #0c0a07}
body[data-theme=ICE] button.d,body[data-theme=ICE] button:active{box-shadow:0 0 0 #93a5b3}
body[data-theme=SUNSET] button.d,body[data-theme=SUNSET] button:active{box-shadow:0 0 0 #12061f}
body[data-theme=GREEN] button.d,body[data-theme=GREEN] button:active{box-shadow:0 0 0 #050806}
body[data-theme=STEEL] button.d,body[data-theme=STEEL] button:active{box-shadow:0 0 0 #4b5156}
button.l{background:#e4572e}
body[data-theme=AMBER] button.l{background:#c96a00}
body[data-theme=ICE] button.l{background:#1677c9}
body[data-theme=SUNSET] button.l{background:#e0407f}
body[data-theme=GREEN] button.l{background:#17803a}
body[data-theme=STEEL] button.l{background:#c2410c}
body[data-theme=PURPLE] button.l{background:#6b4be8}
option{background:#e6e2d6;color:#33322e}
body[data-theme=AMBER] option{background:#352a1e;color:#ffc46b}
body[data-theme=ICE] option{background:#eaf2f7;color:#1d3142}
body[data-theme=SUNSET] option{background:#45206b;color:#ffd9f0}
body[data-theme=GREEN] option{background:#1b2a1f;color:#8dfc9c}
body[data-theme=STEEL] option{background:#c3c9ce;color:#14181b}
#rsb.bar{color:#c22d12}
body[data-theme=AMBER] #rsb.bar{color:#ff6b52}
body[data-theme=SUNSET] #rsb.bar{color:#ff6b52}
body[data-theme=GREEN] #rsb.bar{color:#ff6b52}
#rsb.bar .led{background:#c22d12}
body[data-theme=AMBER] #rsb.bar .led{background:#ff6b52}
body[data-theme=SUNSET] #rsb.bar .led{background:#ff6b52}
body[data-theme=GREEN] #rsb.bar .led{background:#ff6b52}
#tabs .l{background:#33322e;color:#e6e2d6}
body[data-theme=AMBER] #tabs .l{background:#ffc46b;color:#352a1e}
body[data-theme=ICE] #tabs .l{background:#1d3142;color:#eaf2f7}
body[data-theme=SUNSET] #tabs .l{background:#ffd9f0;color:#45206b}
body[data-theme=GREEN] #tabs .l{background:#8dfc9c;color:#1b2a1f}
body[data-theme=STEEL] #tabs .l{background:#14181b;color:#c3c9ce}
#pads{background:#b7b2a3}
body[data-theme=AMBER] #pads{background:#120f0b}
body[data-theme=ICE] #pads{background:#a9bac7}
body[data-theme=SUNSET] #pads{background:#1a0a30}
body[data-theme=GREEN] #pads{background:#070b08}
body[data-theme=STEEL] #pads{background:linear-gradient(#3f4549,#5d6469)}
.p{background:linear-gradient(#505257,#45474b 40%,#3a3c40);color:#b9b7ae}
body[data-theme=AMBER] .p{background:linear-gradient(#3b3023,#2b231a 40%,#211a12);color:#d79b4a}
body[data-theme=ICE] .p{background:linear-gradient(#3d5f7c,#2d4a63 40%,#233c52);color:#b9d5e8}
body[data-theme=SUNSET] .p{background:linear-gradient(#4a2474,#331654 40%,#260f40);color:#7de3f4}
body[data-theme=GREEN] .p{background:linear-gradient(#22352a,#162219 40%,#101912);color:#63c974}
body[data-theme=STEEL] .p{background:linear-gradient(160deg,#4c5257,#2b2f33 45%,#1d2023);color:#c8ced3}
[data-k="29"]{color:#c22d12!important}
body[data-theme=AMBER] [data-k="29"]{color:#ff6b52!important}
body[data-theme=SUNSET] [data-k="29"]{color:#ff6b52!important}
body[data-theme=GREEN] [data-k="29"]{color:#ff6b52!important}
[data-k="24"]{color:#1d7a48!important}
body[data-theme=AMBER] [data-k="24"]{color:#4fe08a!important}
body[data-theme=SUNSET] [data-k="24"]{color:#4fe08a!important}
body[data-theme=GREEN] [data-k="24"]{color:#4fe08a!important}
#snd{background:#e4572e!important}
body[data-theme=AMBER] #snd{background:#c96a00!important}
body[data-theme=ICE] #snd{background:#1677c9!important}
body[data-theme=SUNSET] #snd{background:#e0407f!important}
body[data-theme=GREEN] #snd{background:#17803a!important}
body[data-theme=STEEL] #snd{background:#c2410c!important}
body[data-theme=PURPLE] #snd{background:#6b4be8!important}
#wheel{background:radial-gradient(circle at 50% 42%,#f0ede3,#d8d3c5 62%,#b9b4a4 64%,#8f8a7b 70%,#b3ae9e 71%)}
body[data-theme=AMBER] #wheel{background:radial-gradient(circle at 50% 42%,#4a3b29,#33281b 62%,#1c150d 64%,#0c0906 70%,#2a2117 71%)}
body[data-theme=ICE] #wheel{background:radial-gradient(circle at 50% 42%,#f7fbfd,#dbe7ef 62%,#a9bac7 64%,#7c91a1 70%,#b4c4cf 71%)}
body[data-theme=SUNSET] #wheel{background:radial-gradient(circle at 50% 42%,#ffc94d,#ff7a59 45%,#d63384 62%,#3a1560 64%,#1b0833 70%,#5a2488 71%)}
body[data-theme=GREEN] #wheel{background:radial-gradient(circle at 50% 42%,#2a4232,#1c2d22 62%,#0d1610 64%,#050806 70%,#1a281e 71%)}
body[data-theme=STEEL] #wheel{background:radial-gradient(circle,rgba(0,0,0,0) 61%,#4b5156 64%,#23272a 70%,#8f969c 71%),conic-gradient(#eef1f3,#8d949a 12%,#dfe3e6 25%,#7f868c 38%,#eef1f3 50%,#8d949a 62%,#dfe3e6 75%,#7f868c 88%,#eef1f3)}
#dent:after{background:radial-gradient(circle at 50% 70%,#d9d4c6,#a29d8d)}
body[data-theme=AMBER] #dent:after{background:radial-gradient(circle at 50% 70%,#5a4731,#241b11)}
body[data-theme=ICE] #dent:after{background:radial-gradient(circle at 50% 70%,#e3edf3,#93a5b3)}
body[data-theme=SUNSET] #dent:after{background:radial-gradient(circle at 50% 70%,#ffd98a,#c43a78)}
body[data-theme=GREEN] #dent:after{background:radial-gradient(circle at 50% 70%,#34523e,#101912)}
body[data-theme=STEEL] #dent:after{background:radial-gradient(circle at 50% 70%,#dfe3e6,#767d83)}
#xy{background:linear-gradient(rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,linear-gradient(90deg,rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,#36383c}
body[data-theme=AMBER] #xy{background:linear-gradient(rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,linear-gradient(90deg,rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,#15110c}
body[data-theme=ICE] #xy{background:linear-gradient(rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,linear-gradient(90deg,rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,#1f3547}
body[data-theme=SUNSET] #xy{background:linear-gradient(rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,linear-gradient(90deg,rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,#1a0a30}
body[data-theme=GREEN] #xy{background:linear-gradient(rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,linear-gradient(90deg,rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,#0a100c}
body[data-theme=STEEL] #xy{background:linear-gradient(rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,linear-gradient(90deg,rgba(255,255,255,0.067) 1px,rgba(0,0,0,0) 1px) 0 0/25% 25%,#23272a}
#dot{background:#e4572e;box-shadow:0 0 16px #e4572e}
body[data-theme=AMBER] #dot{background:#c96a00;box-shadow:0 0 16px #c96a00}
body[data-theme=ICE] #dot{background:#1677c9;box-shadow:0 0 16px #1677c9}
body[data-theme=SUNSET] #dot{background:#e0407f;box-shadow:0 0 16px #e0407f}
body[data-theme=GREEN] #dot{background:#17803a;box-shadow:0 0 16px #17803a}
body[data-theme=STEEL] #dot{background:#c2410c;box-shadow:0 0 16px #c2410c}
body[data-theme=PURPLE] #dot{background:#6b4be8;box-shadow:0 0 16px #6b4be8}
small{color:#6d695d}
body[data-theme=AMBER] small{color:#a98352}
body[data-theme=ICE] small{color:#557083}
body[data-theme=SUNSET] small{color:#b08ad0}
body[data-theme=GREEN] small{color:#58a065}
body[data-theme=STEEL] small{color:#343b40}
@media(min-width:860px){body[data-t=pads] #tabs [data-t=keys]{background:#33322e;color:#e6e2d6}
body[data-theme=AMBER] #tabs [data-t=keys]{background:#ffc46b;color:#352a1e}
body[data-theme=ICE] #tabs [data-t=keys]{background:#1d3142;color:#eaf2f7}
body[data-theme=SUNSET] #tabs [data-t=keys]{background:#ffd9f0;color:#45206b}
body[data-theme=GREEN] #tabs [data-t=keys]{background:#8dfc9c;color:#1b2a1f}
body[data-theme=STEEL] #tabs [data-t=keys]{background:#14181b;color:#c3c9ce}}}
@supports not (display:grid){header>*+*{margin-left:8px}
#rsb.bar>*+*{margin-left:5px}
#box{display:block;display:block;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#box>*+*{margin-top:12px}
#tabs{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#tabs>*:nth-child(4n+1){width:calc((100% - 24px) * 0.25);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
#tabs>*:nth-child(4n+2){width:calc((100% - 24px) * 0.25);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
#tabs>*:nth-child(4n+3){width:calc((100% - 24px) * 0.25);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
#tabs>*:nth-child(4n+4){width:calc((100% - 24px) * 0.25);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#tabs>*:nth-child(n+5){margin-top:8px}
#pads{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#pads>*:nth-child(4n+1){width:calc((100% - 27px) * 0.25);-webkit-flex:none;flex:none;margin-right:9px;margin-top:0;margin-left:0}
#pads>*:nth-child(4n+2){width:calc((100% - 27px) * 0.25);-webkit-flex:none;flex:none;margin-right:9px;margin-top:0;margin-left:0}
#pads>*:nth-child(4n+3){width:calc((100% - 27px) * 0.25);-webkit-flex:none;flex:none;margin-right:9px;margin-top:0;margin-left:0}
#pads>*:nth-child(4n+4){width:calc((100% - 27px) * 0.25);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#pads>*:nth-child(n+5){margin-top:9px}
.row{display:block;display:block;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.row>*+*{margin-top:8px}
.r6{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r6>*:nth-child(7n+1){width:calc((100% - 36px) * 0.12048);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(7n+2){width:calc((100% - 36px) * 0.12048);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(7n+3){width:calc((100% - 36px) * 0.12048);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(7n+4){width:calc((100% - 36px) * 0.12048);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(7n+5){width:calc((100% - 36px) * 0.16867);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(7n+6){width:calc((100% - 36px) * 0.16867);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(7n+7){width:calc((100% - 36px) * 0.18072);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r6>*:nth-child(n+8){margin-top:6px}
.r4{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r4>*:nth-child(4n+1){width:calc((100% - 24px) * 0.25);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r4>*:nth-child(4n+2){width:calc((100% - 24px) * 0.25);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r4>*:nth-child(4n+3){width:calc((100% - 24px) * 0.25);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r4>*:nth-child(4n+4){width:calc((100% - 24px) * 0.25);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r4>*:nth-child(n+5){margin-top:8px}
.r5{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r5>*:nth-child(5n+1){width:calc((100% - 32px) * 0.2);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r5>*:nth-child(5n+2){width:calc((100% - 32px) * 0.2);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r5>*:nth-child(5n+3){width:calc((100% - 32px) * 0.2);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r5>*:nth-child(5n+4){width:calc((100% - 32px) * 0.2);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r5>*:nth-child(5n+5){width:calc((100% - 32px) * 0.2);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r5>*:nth-child(n+6){margin-top:8px}
.r2{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r2>*:nth-child(2n+1){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r2>*:nth-child(2n+2){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r2>*:nth-child(n+3){margin-top:8px}
.r3{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r3>*:nth-child(3n+1){width:calc((100% - 16px) * 0.375);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r3>*:nth-child(3n+2){width:calc((100% - 16px) * 0.3125);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.r3>*:nth-child(3n+3){width:calc((100% - 16px) * 0.3125);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r3>*:nth-child(n+4){margin-top:8px}
#xfx{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#xfx>*:nth-child(2n+1){width:calc((100% - 100px) * 1);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
#xfx>*:nth-child(2n+2){width:92px;-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#xfx>*:nth-child(n+3){margin-top:8px}
#deck{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap;-webkit-align-items:center;align-items:center}
#deck>*:nth-child(2n+1){width:calc((100% - 14px) * 0.5);-webkit-flex:none;flex:none;margin-right:14px;margin-top:0;margin-left:0}
#deck>*:nth-child(2n+2){width:calc((100% - 14px) * 0.5);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#deck>*:nth-child(n+3){margin-top:14px}
#nav{display:block;display:block;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#nav>*+*{margin-top:8px}}</style>
<body data-t=pads><div id=box>
<header><b>S2000</b><i>Rosetta OS</i><span id=st>Connecting</span></header>
<div id=glass><canvas id=lcd width=856 height=200 aria-label="The S2000's screen"></canvas>
<div id=soft><button data-k=9 aria-label="Left soft key">&#9650;</button><button id=col aria-label="Next colour"><i></i>COLOUR</button><button data-k=21 aria-label="Right soft key">&#9650;</button></div></div>
<div id=tabs><button data-t=pads>PADS</button><button data-t=keys>MENU</button><button data-t=xy>XY PAD</button><span id=rsslot></span></div>
<section id=A><div class="row r6"><button data-b=0>A</button><button data-b=1>B</button><button data-b=2>C</button><button data-b=3>D</button><button id=full>FULL LEVEL</button><button id=lev>16 LEVELS</button><button id=hold aria-pressed=false>HOLD</button></div><div id=pads></div></section>
<section id=B><div id=deck><div id=wheel role=slider aria-label="Data wheel" tabindex=0><div id=dent></div></div>
<div id=nav><div class="row r2"><button data-k=4 aria-label="Page back">&#9664; PAGE</button><button data-k=0 aria-label="Next page">PAGE &#9654;</button></div>
<div class="row r2"><button data-k=20 aria-label="Group back">&#9664; GROUP</button><button data-k=16 aria-label="Next group">GROUP &#9654;</button></div>
<div class="row r2"><button data-k=1>EDIT</button><button data-k=5>EXIT</button></div></div></div>
<div class="row r4"><button data-k=8>LOAD</button><button data-k=25>SAVE</button><button data-k=17>MULTI</button><button data-k=12>EFFECTS</button></div>
<div class="row r4"><button data-k=13>GLOBAL</button><button data-k=29>&#9679; REC</button><button data-k=24>&#9654; PLAY</button><select id=ch aria-label="MIDI channel"></select></div>
<button id=snd style="width:100%;margin-bottom:10px">SOUNDS FROM THIS PHONE</button><button id=knb style="width:100%;margin-bottom:10px">KNOBS: FILTER, ENVELOPES</button><button id=ban style="width:100%;margin-bottom:10px">ANALOG: PATCH CABLES</button><button id=bmx style="width:100%;margin-bottom:10px">MOD MATRIX: LFOS, WHEEL, VELOCITY</button><div class="row r2"><button id=b303>303 BASS LINE</button><button id=bdr>DRUM MACHINE</button></div><button id=bsc style="width:100%;margin-bottom:10px">SCOPES: ALL + EVERY CHANNEL</button><div class="row r4" role=group aria-label="Screen saver: the scopes on the S2000's screen when nobody is at it"><button data-v=0>SAVER OFF</button><button data-v=1>1 MIN</button><button data-v=5>5 MIN</button><button data-v=15>15 MIN</button></div><button id=bsp style="width:100%;margin-bottom:10px;display:flex;align-items:center;gap:14px;text-align:left;padding:12px 14px;background:#1d3b31;color:#cfeee0"><svg viewBox="0 0 120 96" width=120 height=96 aria-hidden=true style="flex:none" fill=none stroke=currentColor stroke-width=3 stroke-linecap=round stroke-linejoin=round><rect x=36 y=4 width=48 height=26 rx=3 /><path d="M52 34h16"/><rect x=8 y=10 width=14 height=20 rx=3 /><circle cx=15 cy=22 r=3 /><rect x=98 y=10 width=14 height=20 rx=3 /><circle cx=105 cy=22 r=3 /><rect x=8 y=68 width=14 height=20 rx=3 /><circle cx=15 cy=80 r=3 /><rect x=98 y=68 width=14 height=20 rx=3 /><circle cx=105 cy=80 r=3 /><ellipse cx=60 cy=72 rx=20 ry=8 /><circle cx=60 cy=62 r=10 fill="rgba(0,0,0,0.2)"/><path d="M50 60c-4 0-4 6 0 6M70 60c4 0 4 6 0 6M57 52.5l3-4 3 4"/><path d="M34 50a30 30 0 0 1 0-18M86 50a30 30 0 0 0 0-18" stroke-width=2.5 opacity=.7 /></svg><span><span style="display:block;font-size:22px;letter-spacing:1px">SPACE</span><span style="font-weight:500;font-size:13px">Surround sound design: animals, cars, planes, dragons and whales moving around you</span></span></button><div class="row r3"><select id=th aria-label="Theme"></select><button id=view>NEXT VIEW</button><button id=upd>UPDATE PANEL</button></div></section>
<section id=C><div class=row id=xfx><select id=xe aria-label=Effect disabled><option>Asking the S2000...</option></select><button id=xo aria-pressed=false disabled>OFF</button></div><div id=xy><div id=dot></div><span class=ax style="left:10px;bottom:8px" id=lx></span><span class=ax style="left:10px;top:8px" id=ly></span></div>
<div class="row r2"><label><small>Sideways</small><select id=cx style="width:100%"></select></label><label><small>Up and down</small><select id=cy style="width:100%"></select></label></div></section>
<div class="row r5" id=show role=group aria-label="On the S2000's screen" style="grid-template-columns:repeat(6,1fr);gap:6px"><button data-s=0>16 x 2</button><button data-s=1>LISTS</button><button data-s=3>HOME</button><button data-s=2>DANCE</button><button data-s=5>SCOPE</button><button id=tap>TAP BEAT</button></div>
</div><script>var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var e_1, _a, e_2, _b, e_3, _c, e_4, _d;
var $ = function (i) { return document.getElementById(i); }, all = function (s) { return __spreadArray([], __read(document.querySelectorAll(s)), false); }, N = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'];
var CC = [[103, 'FX wet'], [104, 'FX time'], [105, 'FX feedback'], [106, 'FX rate'], [107, 'FX input'], [20, 'Synth CC 20'], [21, 'Synth CC 21'], [22, 'Synth CC 22'], [23, 'Synth CC 23'], [24, 'Synth CC 24'], [25, 'Synth CC 25'], [1, 'Mod wheel'], [7, 'Volume']];
var keep = function (k, v) { try {
    if (v === undefined)
        return localStorage[k];
    localStorage[k] = v;
}
catch (e) { } };
var ws, g = $('lcd').getContext('2d'), bank = +(keep('bank') || 0), full = 0, lev = 0, latch = 0, src = 36, q = {}, last = {};
var VER = '__VER__';
var raw = function (a, b, c) { if (ws && ws.readyState == 1)
    ws.send(new Uint8Array([a, b, c])); }, tx = function (s, a, b) { return raw(s | +$('ch').value, a, b); };
for (var i = 1; i < 17; i++)
    $('ch').add(new Option('MIDI ' + i, i - 1));
$('ch').value = keep('ch') || __CH__;
var TH = ['RAINBOW', 'CLASSIC', 'AMBER', 'ICE', 'SUNSET', 'GREEN', 'STEEL', 'PURPLE'];
var cells = new Uint8Array(257);
TH.forEach(function (n, i) { return $('th').add(new Option('THEME: ' + n, i)); });
function theme(i) { if (!TH[i])
    return; document.body.dataset.theme = TH[i]; $('th').value = i; keep('th', i); var c = getComputedStyle(document.body); var on = c.getPropertyValue('--lcd-on').trim(); document.body.style.setProperty('--mix', on == 'rainbow' ? 'linear-gradient(90deg,red,#ff0,#0f0,#0ff,#44f,#f0f)' : on.includes(',') ? "linear-gradient(90deg,".concat(on, ")") : "linear-gradient(90deg,".concat(on, " 60%,").concat(c.getPropertyValue('--lcd').trim(), " 60%)")); document.querySelector('[name=theme-color]').content = c.getPropertyValue('--case').trim(); draw(cells); }
var swap = function (i) { theme(i); if (ws.readyState == 1)
    ws.send('theme ' + i); };
$('th').onchange = function () { return swap(+$('th').value); };
$('col').onclick = function () { return swap((+$('th').value + 1) % TH.length); };
function draw(b) {
    cells = b;
    var c = getComputedStyle(document.body), v = function (n) { return c.getPropertyValue(n).trim(); }, no = v('--lcd-off');
    var yes = v('--lcd-on');
    g.fillStyle = v('--lcd');
    g.fillRect(0, 0, 856, 200);
    if (yes == 'rainbow') {
        yes = g.createLinearGradient(0, 0, 856, 0);
        for (var i = 0; i <= 12; i++)
            yes.addColorStop(i / 12, "hsl(".concat(i * 30, ",100%,").concat(i > 6 && i < 10 ? 68 : 55, "%)"));
    }
    else if (yes.includes(',')) {
        var a_1 = yes.split(',');
        yes = g.createLinearGradient(0, 0, 856, 0);
        a_1.forEach(function (x, i) { return yes.addColorStop(i / (a_1.length - 1), x.trim()); });
    }
    for (var c_1 = 0; c_1 < 32; c_1++)
        for (var y = 0; y < 8; y++) {
            var r = b[1 + c_1 * 8 + y];
            for (var x = 0; x < 5; x++) {
                g.fillStyle = r >> (4 - x) & 1 ? yes : no;
                g.fillRect(16 + (c_1 & 15) * 52 + x * 9, 12 + (c_1 >> 4) * 92 + y * 10, 8, 9);
            }
        }
}
theme(+(keep('th') || 0));
var say = function (t, bad) { $('st').textContent = t; $('st').className = bad ? 'bad' : ''; };
function go() {
    ws = new WebSocket('ws://' + location.hostname + ':81/');
    ws.binaryType = 'arraybuffer';
    ws.onmessage = function (e) {
        if (typeof e.data != 'string')
            return draw(new Uint8Array(e.data));
        var _a = __read(e.data.split(' '), 2), k = _a[0], v = _a[1];
        if (k == 'build') {
            var b = e.data.slice(6);
            if (b != VER && keep('got') != b) {
                keep('got', b);
                location.reload();
            }
            return;
        }
        if (k == 'theme')
            return theme(+v);
        if (k == 'saver')
            return all('[data-v]').forEach(function (b) { return b.classList.toggle('l', b.dataset.v == v); });
        if (k == 'show')
            return all('[data-s]').forEach(function (b) { return b.classList.toggle('l', b.dataset.s == v); });
        document.body.classList.toggle('off', k != '2');
        if (k != '2')
            free();
        k == '2' ? say('v' + v) : k == '1' ? say('Pads are off: start the S2000 with the 0.36 stick in', 1) : say('Waiting for the S2000', 1);
    };
    ws.onclose = function () { Object.keys(on).forEach(function (k) { return off(k, 1); }); document.body.classList.add('off'); say('Panel is gone, trying again', 1); setTimeout(go, 1000); };
}
go();
var kd = {};
var kup = function (id) { var b = kd[id]; if (b) {
    delete kd[id];
    b.classList.remove('d');
    raw(1, +b.dataset.k, 0);
} };
all('[data-k]').forEach(function (b) {
    b.onpointerdown = function (e) { e.preventDefault(); kup(e.pointerId); kd[e.pointerId] = b; b.classList.add('d'); raw(1, +b.dataset.k, 1); };
    b.onkeydown = function (e) { if ((e.key == ' ' || e.key == 'Enter') && !e.repeat) {
        e.preventDefault();
        e.stopPropagation();
        tap(+b.dataset.k);
    } };
});
var tap = function (k) { raw(1, k, 1); setTimeout(function () { return raw(1, k, 0); }, 60); };
$('lcd').onpointerdown = function (e) { var r = $('lcd').getBoundingClientRect(); if (e.clientY - r.top > r.height / 2)
    tap(e.clientX - r.left < r.width / 2 ? 9 : 21); };
var ang = null, turn = 0, acc = 0;
var W = $('wheel'), at = function (e) { var r = W.getBoundingClientRect(); return Math.atan2(e.clientY - r.top - r.height / 2, e.clientX - r.left - r.width / 2) * 180 / Math.PI; };
var step = function (n) { if (n)
    raw(2, n & 255, 0); }, spin = function (d) { turn += d; acc += d; $('dent').style.transform = "rotate(".concat(turn, "deg)"); var n = Math.trunc(acc / 15); acc -= n * 15; step(n); };
W.onpointerdown = function (e) { W.setPointerCapture(e.pointerId); ang = at(e); };
W.onpointermove = function (e) { if (ang === null)
    return; var a = at(e); var d = a - ang; if (d > 180)
    d -= 360; if (d < -180)
    d += 360; ang = a; spin(d); };
W.onpointerup = W.onpointercancel = function () { return ang = null; };
try {
    for (var _e = __values([W, $('lcd')]), _f = _e.next(); !_f.done; _f = _e.next()) {
        var w = _f.value;
        w.addEventListener('wheel', function (e) { e.preventDefault(); spin(e.deltaY > 0 ? -15 : 15); }, { passive: false });
    }
}
catch (e_1_1) { e_1 = { error: e_1_1 }; }
finally {
    try {
        if (_f && !_f.done && (_a = _e.return)) _a.call(_e);
    }
    finally { if (e_1) throw e_1.error; }
}
var pads = [], on = {};
for (var r = 3; r >= 0; r--)
    for (var c = 0; c < 4; c++) {
        var d = document.createElement('div');
        d.className = 'p';
        d.i = r * 4 + c;
        d.append(document.createElement('span'), document.createElement('span'));
        $('pads').append(d);
        pads[d.i] = d;
    }
var note = function (i) { return lev ? src : 36 + bank * 16 + i; }, noteName = function (n) { return N[n % 12] + (Math.floor(n / 12) - 2); };
var label = function () { pads.forEach(function (d, i) { d.children[0].textContent = 'ABCD'[bank] + String(i + 1).padStart(2, 0); d.children[1].textContent = lev ? (i + 1) * 8 - 1 : noteName(note(i)); }); all('[data-b]').forEach(function (b) { return b.classList.toggle('l', +b.dataset.b == bank); }); $('full').classList.toggle('l', !!full); $('lev').classList.toggle('l', !!lev); $('hold').classList.toggle('l', !!latch); $('hold').setAttribute('aria-pressed', !!latch); };
label();
var free = function (f) { return Object.keys(on).forEach(function (k) { if (on[k].up && (!f || f(on[k])))
    off(k, 1); }); };
function hit(id, i, v) { off(id, 1); var n = note(i), c = +$('ch').value; free(Object.values(on).some(function (o) { return !o.up; }) ? function (o) { return o.n == n && o.s == c; } : 0); if (lev)
    v = (i + 1) * 8 - 1;
else {
    src = n;
    if (full)
        v = 127;
} on[id] = { d: pads[i], n: n, s: +$('ch').value }; lit(pads[i], 130 - v); tx(0x90, n, v); }
function lit(d, h) { var c = h == null ? '' : 'hsl(' + h + ',85%,55%)'; d.style.background = c; d.style.boxShadow = c && '0 0 18px ' + c; d.classList.toggle('on', h != null); }
function off(id, stop) { var h = on[id]; if (h && latch && !stop)
    h.up = 1;
else if (h) {
    delete on[id];
    raw(0x80 | h.s, h.n, 0);
    if (!Object.values(on).some(function (o) { return o.d == h.d; }))
        lit(h.d);
} }
$('pads').addEventListener('pointerdown', function (e) {
    var d = e.target;
    if (d.i === undefined)
        return;
    e.preventDefault();
    d.releasePointerCapture && d.hasPointerCapture(e.pointerId) && d.releasePointerCapture(e.pointerId);
    var r = d.getBoundingClientRect();
    hit(e.pointerId, d.i, Math.round(127 - 80 * Math.min(1, Math.max(0, (e.clientY - r.top) / r.height))));
});
try {
    for (var _g = __values(['pointerup', 'pointercancel']), _h = _g.next(); !_h.done; _h = _g.next()) {
        var t = _h.value;
        addEventListener(t, function (e) { off(e.pointerId); kup(e.pointerId); });
    }
}
catch (e_2_1) { e_2 = { error: e_2_1 }; }
finally {
    try {
        if (_h && !_h.done && (_b = _g.return)) _b.call(_g);
    }
    finally { if (e_2) throw e_2.error; }
}
try {
    for (var _j = __values(['gesturestart', 'gesturechange']), _k = _j.next(); !_k.done; _k = _j.next()) {
        var t = _k.value;
        document.addEventListener(t, function (e) { return e.preventDefault(); }, { passive: false });
    }
}
catch (e_3_1) { e_3 = { error: e_3_1 }; }
finally {
    try {
        if (_k && !_k.done && (_c = _j.return)) _c.call(_j);
    }
    finally { if (e_3) throw e_3.error; }
}
document.addEventListener('touchmove', function (e) { if (e.touches.length > 1)
    e.preventDefault(); }, { passive: false });
$('pads').addEventListener('touchstart', function (e) { return e.preventDefault(); }, { passive: false });
addEventListener('blur', function () { Object.keys(on).forEach(function (k) { return off(k); }); Object.keys(kd).forEach(kup); });
addEventListener('contextmenu', function (e) { return e.preventDefault(); });
all('[data-b]').forEach(function (b) { return b.onclick = function () { bank = +b.dataset.b; keep('bank', bank); label(); }; });
$('full').onclick = function () { full ^= 1; label(); };
$('lev').onclick = function () { lev ^= 1; label(); };
$('hold').onclick = function () { latch ^= 1; if (!latch)
    free(); label(); };
var PK = 'zxcvasdfqwer1234', GO = { ArrowLeft: 4, ArrowRight: 0, Escape: 5, Enter: 21, Backspace: 9 };
addEventListener('keydown', function (e) {
    if (e.ctrlKey || e.metaKey || e.altKey || e.target.tagName == 'SELECT')
        return;
    var i = PK.indexOf(e.key.toLowerCase());
    if (i >= 0) {
        if (!e.repeat)
            hit('k' + i, i, e.shiftKey ? 127 : 100);
    }
    else if (e.key == 'ArrowUp' || e.key == 'ArrowDown') {
        e.preventDefault();
        spin(e.key == 'ArrowUp' ? 15 : -15);
    }
    else if (e.key in GO && !e.repeat) {
        e.preventDefault();
        tap(GO[e.key]);
    }
});
addEventListener('keyup', function (e) { var i = PK.indexOf(e.key.toLowerCase()); if (i >= 0)
    off('k' + i); });
all('[data-s]').forEach(function (b) { return b.onclick = function () { if (ws.readyState == 1)
    ws.send('show ' + b.dataset.s); }; });
all('[data-v]').forEach(function (b) { return b.onclick = function () { if (ws.readyState == 1)
    ws.send('saver ' + b.dataset.v); }; });
$('tap').onpointerdown = function (e) { e.preventDefault(); if (ws.readyState == 1)
    ws.send('tap'); };
var tab = function (t) { document.body.dataset.t = t; keep('tab', t); all('#tabs button').forEach(function (b) { return b.classList.toggle('l', b.dataset.t == t); }); };
all('#tabs button').forEach(function (b) { return b.onclick = function () { return tab(b.dataset.t); }; });
tab(keep('tab') || 'pads');
try {
    for (var CC_1 = __values(CC), CC_1_1 = CC_1.next(); !CC_1_1.done; CC_1_1 = CC_1.next()) {
        var _l = __read(CC_1_1.value, 2), k = _l[0], n = _l[1];
        $('cx').add(new Option(n, k));
        $('cy').add(new Option(n, k));
    }
}
catch (e_4_1) { e_4 = { error: e_4_1 }; }
finally {
    try {
        if (CC_1_1 && !CC_1_1.done && (_d = CC_1.return)) _d.call(CC_1);
    }
    finally { if (e_4) throw e_4.error; }
}
$('cx').value = keep('cx') || 103;
$('cy').value = keep('cy') || 104;
var lab = function () { $('lx').textContent = $('cx').selectedOptions[0].text + ' \u2192'; $('ly').textContent = '\u2191 ' + $('cy').selectedOptions[0].text; };
$('cx').onchange = $('cy').onchange = function () { last = {}; keep('cx', $('cx').value); keep('cy', $('cy').value); lab(); };
lab();
$('ch').onchange = function () { return keep('ch', $('ch').value); };
var hold = null;
var xy = $('xy');
function pos(e) {
    var r = xy.getBoundingClientRect(), x = Math.min(1, Math.max(0, (e.clientX - r.left) / r.width)), y = Math.min(1, Math.max(0, (e.clientY - r.top) / r.height));
    $('dot').style.left = x * 100 + '%';
    $('dot').style.top = y * 100 + '%';
    q[$('cx').value] = Math.round(x * 127);
    q[$('cy').value] = Math.round((1 - y) * 127);
}
xy.onpointerdown = function (e) { hold = e.pointerId; xy.setPointerCapture(hold); pos(e); };
xy.onpointermove = function (e) { if (e.pointerId === hold)
    pos(e); };
xy.onpointerup = xy.onpointercancel = function (e) { if (e.pointerId === hold)
    hold = null; };
setInterval(function () { for (var k in q) {
    if (last[k] !== q[k])
        tx(0xB0, +k, last[k] = q[k]);
    delete q[k];
} }, 20);
var xn = null, xcur = 0, xlast = +(keep('xlast') || 0), xhot = 0, xbusy = 0;
function xget(n) {
    return __awaiter(this, void 0, void 0, function () { var r, t, b; return __generator(this, function (_a) {
        switch (_a.label) {
            case 0: return [4, fetch('/fx?n=' + n)];
            case 1:
                r = _a.sent();
                return [4, r.text()];
            case 2:
                t = _a.sent();
                if (!r.ok)
                    throw Error(t);
                b = (t.match(/../g) || []).map(function (v) { return parseInt(v, 16); });
                if (b[0] != 70)
                    throw Error('not yet');
                return [2, b];
        }
    }); });
}
function xon() { var on = xcur > 0; $('xo').textContent = on ? 'ON' : 'OFF'; $('xo').setAttribute('aria-pressed', on); $('xo').classList.toggle('l', on); }
function xload() {
    return __awaiter(this, void 0, void 0, function () {
        var b_1, l, i, b, e_5;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    if (xbusy)
                        return [2];
                    xbusy = 1;
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 5, 6, 7]);
                    if (!!xn) return [3, 3];
                    return [4, xget('all')];
                case 2:
                    b_1 = _b.sent(), l = [];
                    for (i = 0; i < b_1.length; i += 36)
                        l.push(String.fromCharCode.apply(String, __spreadArray([], __read(b_1.slice(i + 23, i + 31)), false)).replace(/\0/g, '').trim());
                    if (l.length != b_1[2])
                        throw Error('cut short');
                    xn = l;
                    (_a = $('xe')).replaceChildren.apply(_a, __spreadArray([], __read(l.map(function (n, i) { return new Option(i ? n : 'No effect', i); })), false));
                    _b.label = 3;
                case 3: return [4, xget(0)];
                case 4:
                    b = _b.sent();
                    if (Date.now() - xhot > 1500) {
                        xcur = b[1];
                        if (b[1])
                            xlast = b[1];
                        $('xe').value = b[1];
                    }
                    $('xe').disabled = $('xo').disabled = 0;
                    xon();
                    return [3, 7];
                case 5:
                    e_5 = _b.sent();
                    xn = null;
                    $('xe').replaceChildren(new Option('Effect: waiting for the S2000'));
                    $('xe').disabled = $('xo').disabled = 1;
                    return [3, 7];
                case 6:
                    xbusy = 0;
                    return [7];
                case 7: return [2];
            }
        });
    });
}
function xset(n) { if (!xn)
    return; xhot = Date.now(); xcur = n; if (n) {
    xlast = n;
    keep('xlast', n);
} $('xe').value = n; xon(); tx(0xB0, 102, Math.ceil(n * 128 / xn.length)); }
$('xe').onchange = function () { return xset(+$('xe').value); };
$('xo').onclick = function () { return xset(xcur ? 0 : (xlast || 1)); };
setInterval(function () { if (document.body.dataset.t == 'xy' && !document.hidden)
    xload(); }, 1500);
$('view').onclick = function () { if (ws.readyState == 1)
    ws.send('view'); };
$('upd').onclick = function () { return location = '/update'; };
$('snd').onclick = function () { return location = '/sounds'; };
$('knb').onclick = function () { return location = '/knobs'; };
$('bmx').onclick = function () { return location = '/mods'; };
$('ban').onclick = function () { return location = '/analog'; };
$('b303').onclick = function () { return location = '/303'; };
$('bdr').onclick = function () { return location = '/drums'; };
$('bsc').onclick = function () { return location = '/scope'; };
$('bsp').onclick = function () { return location = '/space'; };
</script><script src=/rs.js></script></html>)WPAGE";
static const char WEB_KNOBS[] PROGMEM = R"WKNOB(<!doctype html><html lang=en><meta charset=utf-8><script>window.__CSSV=[["body",{"--print":"#121315"}]];window.__TA=["#k","#k button"];window.__GF=[[".two","",[1,1],8],[".tabs","",[1,1],8]];(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#141516"><title>S2000 knobs</title>
<style>*{box-sizing:border-box}
body{margin:0 auto;padding:14px 14px 110px;background:#15131f;color:#eceaf6;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:560px}
h1{font-size:20px;margin:0;letter-spacing:-.4px}
header{display:flex;align-items:center;justify-content:space-between;margin-bottom:10px}
#rsb{margin:0 14px 0 auto}
a{color:#b9a5ff;padding:10px 0}
button,select{font:inherit;color:inherit;border:0;border-radius:7px;background:#2c2841;padding:12px;min-height:48px}
button:disabled,select:disabled{opacity:.4}
button:focus-visible,select:focus-visible,input:focus-visible{outline:2px solid #fff;outline-offset:2px}
.pick{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.pick #p{grid-column:1/3}
@supports not (display:grid){.pick{display:flex;flex-wrap:wrap;margin-bottom:-8px}
.pick>*{width:calc(50% - 4px);margin-bottom:8px}
.pick>#p{width:100%}
.pick>:nth-child(2n+3){margin-left:8px}
.f>button{width:calc(100% - 102px)!important;margin-right:0!important}}
#w.x{color:#ff9b8a}
h2{font-size:15px;margin:24px 0 4px;color:#b9a5ff}
.f{display:grid;grid-template-columns:92px 1fr 44px;gap:10px;align-items:center;min-height:46px}
.f output{text-align:right;font-variant-numeric:tabular-nums}
.f.new output{color:#ffb86b}
.f button{grid-column:2/4}
button[aria-pressed=true]{background:#6b4be8;color:#fff}
.two{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.tabs{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-bottom:10px}
[hidden]{display:none!important}
#xt{width:100%}
input[type=range]{width:100%;height:44px;margin:0;background:rgba(0,0,0,0);accent-color:#6b4be8;touch-action:pan-y}
#s,#xs{min-height:22px;margin:10px 0 0;font-weight:500;color:#9d97b8}
#s.bad,#xs.bad{color:#ff9b8a}
#k{position:fixed;left:0;right:0;bottom:0;display:flex;gap:4px;padding:8px 8px calc(8px + 0px);padding:8px 8px calc(8px + env(safe-area-inset-bottom));background:#0d0b15;touch-action:none;-webkit-user-select:none;-webkit-user-select:none;user-select:none}
#k button{flex:1;padding:0;min-height:62px;background:#eceaf6;color:#15131f;touch-action:none}
#k button.d{background:#6b4be8;color:#fff}
summary{cursor:pointer;background:#2c2841;border-radius:7px;padding:13px 12px;margin-top:10px}
details[open] summary{background:#6b4be8}
html{background:#c9cdd1}
body{--print:#121315;color:var(--print);font-weight:700;letter-spacing:.2px;min-height:100vh;max-width:none;background:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='600' height='200'%3E%3Cfilter id='n' x='0' y='0' width='1' height='1'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.006 .75' numOctaves='3' stitchTiles='stitch'/%3E%3CfeColorMatrix values='0 0 0 0 .1 0 0 0 0 .11 0 0 0 0 .13 0 0 0 1.1 -.4'/%3E%3C/filter%3E%3Crect width='600' height='200' filter='url(%23n)'/%3E%3C/svg%3E"),
 linear-gradient(103deg,#dfe2e5,#f6f7f8 14%,#ccd0d4 30%,#eceef0 46%,#bcc1c6 63%,#e8eaec 80%,#c6cacf);background-attachment:fixed}
body>*{max-width:600px;margin-left:auto;margin-right:auto}
header{max-width:none;margin:-14px -14px 14px;padding:7px 14px;padding:7px max(14px,calc(50% - 286px));background:#141516;color:#e4e6e8;box-shadow:0 1px 0 #fff}
h1{font:italic 700 19px Georgia,"Times New Roman",serif;letter-spacing:0}
header a{display:inline-flex;align-items:center;height:28px;padding:0 10px;color:#e4e6e8;background:#222427;border:1px solid #74777a;border-radius:2px;text-decoration:none;font-size:11px;letter-spacing:1px;text-transform:uppercase}
a{color:var(--print)}
h2{color:var(--print);font-size:12px;letter-spacing:2px;text-transform:uppercase;border-bottom:1.5px solid var(--print);padding-bottom:4px}
button,summary,label.b{color:var(--print);border-radius:3px;background:linear-gradient(#f4f5f6,#d3d6d9 30%,#aeb3b8);box-shadow:inset 0 1px 0 #fff,inset 1px 0 0 rgba(255,255,255,0.6),0 0 0 1px #2a2c2f,0 2px 3px rgba(0,0,0,0.467);letter-spacing:.5px}
button:active{background:#a3a8ad;box-shadow:inset 0 2px 3px rgba(0,0,0,0.4),0 0 0 1px #333}
button[aria-pressed=true],details[open] summary,.two .l{color:var(--print);background:linear-gradient(#fff,#f0939f);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 0 10px 1px rgba(255,45,70,0.6)}
.go,label.b{color:var(--print);background:linear-gradient(#fff,#a8e6b9);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 2px 3px rgba(0,0,0,0.467),0 0 10px 1px rgba(31,202,79,0.4)}
button small,.quick small{color:#3a3d41}
select,input[type=text],input:not([type]),#name,li input{color:#ffb547;background:#0b0906;border:0;border-radius:3px;box-shadow:inset 0 0 0 1px #000,inset 0 2px 6px #000,0 1px 0 rgba(255,255,255,0.6);font-family:Consolas,"Courier New",monospace;font-weight:400}
select{-webkit-appearance:none;-webkit-appearance:none;appearance:none;padding-right:28px;background:#0b0906 url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='10' height='6'%3E%3Cpath d='M0 0h10L5 6z' fill='%23ffb547'/%3E%3C/svg%3E") no-repeat right 10px center}
li input{background:#0b0906;color:#ffb547}
.f output{color:#ffb547;background:#0b0906;border-radius:3px;padding:6px 4px;box-shadow:inset 0 0 0 1px #000;font:400 14px Consolas,"Courier New",monospace}
.f.new output{color:#ff6a7c}
input[type=range]{-webkit-appearance:none;-webkit-appearance:none;appearance:none;background:none}
input[type=range]::-webkit-slider-runnable-track{height:6px;border-radius:3px;background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
input[type=range]::-moz-range-track{height:6px;border-radius:3px;background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:20px;height:32px;margin-top:-13px;border-radius:3px;border:0;background:linear-gradient(90deg,#9aa0a5,#f4f5f6 30%,#c8ccd0 46%,#0b0c0d 47%,#0b0c0d 53%,#c8ccd0 54%,#eef0f1 70%,#8d9398);box-shadow:0 0 0 1px #111,0 3px 4px rgba(0,0,0,0.533)}
input[type=range]::-moz-range-thumb{width:20px;height:32px;border-radius:3px;border:0;background:linear-gradient(90deg,#9aa0a5,#f4f5f6 30%,#c8ccd0 46%,#0b0c0d 47%,#0b0c0d 53%,#c8ccd0 54%,#eef0f1 70%,#8d9398);box-shadow:0 0 0 1px #111,0 3px 4px rgba(0,0,0,0.533)}
input[type=range]:disabled{opacity:.45}
input[type=checkbox]{accent-color:#121315}
#s,#xs,#gs,.hint,small,li i{color:#3a3d41}
#s.bad,#xs.bad,#w.x,li button{color:#b3001b}
#s.ok{color:#0a7d32}
li{border-bottom-color:rgba(0,0,0,0.2)}
#bar{background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
#bar b{background:linear-gradient(90deg,#1fca4f,#a8ffbf)}
#k{max-width:none;background:#141516;box-shadow:0 -1px 0 #fff}
#k button{color:#121315;background:linear-gradient(#fff,#e6e8ea 80%,#c9cdd1);box-shadow:inset 0 -3px 0 #b3b8bd,0 0 0 1px #000;border-radius:0 0 4px 4px}
#k button.d{color:#fff;background:linear-gradient(#ffb3bd,#ff2d46);box-shadow:0 0 0 1px #000,0 0 12px 2px rgba(255,45,70,0.6)}
#mx{background:#191a1b;padding:6px;border-radius:3px;box-shadow:inset 0 0 0 1px #000,0 1px 0 rgba(255,255,255,0.467)}
#mx span{color:#9fa3a8}
#mx .d{color:#e4e6e8}
#mx .c{background:#2a2c2f}
#mx .c.no{background:#1e1f21}
#mx .c i{background:#3ddc84;box-shadow:0 0 6px #3ddc84}
#mx .c i.n{background:#ffb300;box-shadow:0 0 6px #ffb300}
#mx .c i.z{background:none;border-color:#e4e6e8;box-shadow:none}
@supports not (--a:0){body{color:#121315}
a{color:#121315}
h2{color:#121315;border-bottom:1.5px solid #121315}
button,summary,label.b{color:#121315}
button[aria-pressed=true],details[open] summary,.two .l{color:#121315}
.go,label.b{color:#121315}}
@supports not (display:grid){#k>*+*{margin-left:4px}
.f{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap;-webkit-align-items:center;align-items:center}
.f>*:nth-child(3n+1){width:92px;-webkit-flex:none;flex:none;margin-right:10px;margin-top:0;margin-left:0}
.f>*:nth-child(3n+2){width:calc((100% - 156px) * 1);-webkit-flex:none;flex:none;margin-right:10px;margin-top:0;margin-left:0}
.f>*:nth-child(3n+3){width:44px;-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.f>*:nth-child(n+4){margin-top:10px}
.two{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.two>*:nth-child(2n+1){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.two>*:nth-child(2n+2){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.two>*:nth-child(n+3){margin-top:8px}
.tabs{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.tabs>*:nth-child(2n+1){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.tabs>*:nth-child(2n+2){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.tabs>*:nth-child(n+3){margin-top:8px}}</style>
<header><h1>Knobs</h1><span id=rsslot></span><a href="/mods">Mods</a>&nbsp;&nbsp;<a href="/">Pads</a></header>
<div class=tabs><button id=ts aria-pressed=true>Sound</button><button id=tx aria-pressed=false>Effect</button></div>
<div id=fx hidden><select id=xt aria-label=Effect disabled></select><p id=xs role=status>Asking the S2000...</p><details id=gd><summary>More effects</summary><p id=gs role=status>They come from this panel and stay in the S2000 until it is switched off. The ones that ring need a rich sound: drums, noise or low notes. Time tunes them.</p><div id=gl></div></details><div id=xf></div></div>
<div id=snd><div class=pick><select id=p aria-label=Program disabled></select><select id=g aria-label=Keygroup disabled></select><button id=u disabled>Undo all</button><select id=m aria-label="Saved sounds" disabled></select><button id=w disabled>Save sound</button></div><p id=s role=status>Asking the S2000...</p><div id=f></div></div><div id=k></div>
<script>var __assign = (this && this.__assign) || function () {
    __assign = Object.assign || function(t) {
        for (var s, i = 1, n = arguments.length; i < n; i++) {
            s = arguments[i];
            for (var p in s) if (Object.prototype.hasOwnProperty.call(s, p))
                t[p] = s[p];
        }
        return t;
    };
    return __assign.apply(this, arguments);
};
var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var AK = '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.', two = function (v) { return [v & 127, v >> 7]; }, nibs = function (b) { return b.flatMap(function (v) { return [v & 15, v >> 4]; }); };
var toHex = function (b) { return b.map(function (x) { return x.toString(16).padStart(2, 0); }).join(''); }, fromHex = function (s) { return (s.match(/../g) || []).map(function (x) { return parseInt(x, 16); }); };
var msg = function (ch, op) {
    var a = [];
    for (var _i = 2; _i < arguments.length; _i++) {
        a[_i - 2] = arguments[_i];
    }
    return __spreadArray(__spreadArray([0xF0, 0x47, ch, op, 0x48], __read(a), false), [0xF7], false);
};
var split = function (b) {
    var e_1, _a;
    var r = [];
    var m = null;
    try {
        for (var b_1 = __values(b), b_1_1 = b_1.next(); !b_1_1.done; b_1_1 = b_1.next()) {
            var x = b_1_1.value;
            if (x == 0xF0)
                m = [];
            if (m)
                m.push(x);
            if (x == 0xF7 && m) {
                r.push(m);
                m = null;
            }
        }
    }
    catch (e_1_1) { e_1 = { error: e_1_1 }; }
    finally {
        try {
            if (b_1_1 && !b_1_1.done && (_a = b_1.return)) _a.call(b_1);
        }
        finally { if (e_1) throw e_1.error; }
    }
    return r;
};
var part = function (ch, op, item, kg, at, n) { return msg.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([ch, op], __read(two(item)), false), [kg], false), __read(two(at)), false), __read(two(n)), false)); };
var put = function (ch, op, item, kg, at, b) { return msg.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray(__spreadArray([ch, op], __read(two(item)), false), [kg], false), __read(two(at)), false), __read(two(b.length)), false), __read(nibs(b)), false)); };
var piece = function (m, n) { var d = m.slice(12, -1); if (d.length != 2 * n)
    throw Error('The answer was cut short'); return Array.from({ length: n }, function (_, i) { return d[2 * i] | d[2 * i + 1] << 4; }); };
var names = function (m) { return Array.from({ length: m[5] | m[6] << 7 }, function (_, k) { return m.slice(7 + 12 * k, 19 + 12 * k).map(function (c) { return AK[c] || ' '; }).join('').trim(); }); };
var F = [['Filter', 'Cutoff', 'k', 7, 0, 99], ['Filter', 'Resonance', 'k', 0x95, 0, 15], ['Filter', 'Key track', 'k', 8, -24, 24], ['Filter', 'Env amount', 'k', 0x99, -50, 50, 'fe'],
    ['Volume envelope', 'Attack', 'k', 12, 0, 99], ['Volume envelope', 'Decay', 'k', 13, 0, 99], ['Volume envelope', 'Sustain', 'k', 14, 0, 99], ['Volume envelope', 'Release', 'k', 15, 0, 99],
    ['Filter envelope', 'Attack', 'k', 20, 0, 99], ['Filter envelope', 'Decay', 'k', 21, 0, 99], ['Filter envelope', 'Sustain', 'k', 22, 0, 99], ['Filter envelope', 'Release', 'k', 23, 0, 99],
    ['Vibrato', 'Rate', 'h', 33, 0, 99], ['Vibrato', 'Depth', 'h', 34, 0, 99], ['Vibrato', 'Delay', 'h', 35, 0, 99], ['Vibrato', 'Mod wheel', 'h', 36, 0, 99],
    ['Output', 'Loudness', 'h', 25, 0, 99], ['Output', 'Velocity', 'h', 26, -50, 50], ['Output', 'Pan', 'h', 24, -50, 50], ['Output', 'Tune', 'h', 66, -50, 50]];
var sgn = function (v, f) { return f[4] < 0 && v > 127 ? v - 256 : v; }, byte = function (v) { return v & 255; }, lim = function (v, f) { return Math.max(f[4], Math.min(f[5], v)); };
var KR = [[7, 17], [0x95, 11]], HR = [[24, 13], [42, 1], [66, 1], [0x56, 1]];
function change(ch, item, was, now, f, v, kg) {
    var e_2, _a;
    var out = [], set = function (op, k, o, old, at, x) { if (o[at] !== x) {
        o[at] = x;
        out.push(put(ch, op, item, k, at, [x]));
    } };
    if (f[2] == 'h') {
        set(0x28, 0, now.h, was.h, f[3], byte(v));
        return out;
    }
    var on = now.k.map(function (_, i) { return i; }).filter(function (i) { return kg < 0 || i == kg; }), d = v - sgn(was.k[on[0]][f[3]], f);
    if (f[6] == 'fe' && d)
        set(0x28, 0, now.h, was.h, 0x56, 10);
    try {
        for (var on_1 = __values(on), on_1_1 = on_1.next(); !on_1_1.done; on_1_1 = on_1.next()) {
            var i = on_1_1.value;
            var o = now.k[i];
            set(0x2A, i, o, was.k[i], f[3], byte(lim(sgn(was.k[i][f[3]], f) + d, f)));
            if (f[6] == 'fe' && d && !o[0x9C] && !o[0x9E]) {
                set(0x2A, i, o, 0, 0x9C, 99);
                set(0x2A, i, o, 0, 0x9E, 99);
            }
        }
    }
    catch (e_2_1) { e_2 = { error: e_2_1 }; }
    finally {
        try {
            if (on_1_1 && !on_1_1.done && (_a = on_1.return)) _a.call(on_1);
        }
        finally { if (e_2) throw e_2.error; }
    }
    return out;
}
var same = function (ch, op, item, k, o, from, _a) {
    var _b = __read(_a, 2), at = _b[0], n = _b[1];
    var b = Array.from({ length: n }, function (_, i) { return from[at + i]; });
    if (b.every(function (x, i) { return x === o[at + i]; }))
        return [];
    b.forEach(function (x, i) { return o[at + i] = x; });
    return [put(ch, op, item, k, at, b)];
};
var undo = function (ch, item, was, now) { now = JSON.parse(JSON.stringify(now)); return __spreadArray(__spreadArray([], __read(HR.flatMap(function (r) { return same(ch, 0x28, item, 0, now.h, was.h, r); })), false), __read(was.k.flatMap(function (k, i) { return KR.flatMap(function (r) { return same(ch, 0x2A, item, i, now.k[i], k, r); }); })), false); };
var KEEP = HR.filter(function (_a) {
    var _b = __read(_a, 1), o = _b[0];
    return o != 42 && o != 66;
}), grab = function (s) { return ({ h: Object.fromEntries(KEEP.flatMap(function (_a) {
        var _b = __read(_a, 2), o = _b[0], n = _b[1];
        return Array.from({ length: n }, function (_, i) { return [o + i, s.h[o + i]]; });
    })), k: s.k.map(function (k) { return (__assign({}, k)); }) }); };
var recall = function (ch, item, now, p) { return __spreadArray(__spreadArray([], __read(KEEP.flatMap(function (r) { return same(ch, 0x28, item, 0, now.h, p.h, r); })), false), __read(now.k.flatMap(function (o, i) { return KR.flatMap(function (r) { return same(ch, 0x2A, item, i, o, p.k[Math.min(i, p.k.length - 1)], r); }); })), false); };
var fits = function (p) { return !!p && !!p.h && Array.isArray(p.k) && p.k.length > 0 && KEEP.every(function (_a) {
    var _b = __read(_a, 2), o = _b[0], n = _b[1];
    return Array.from({ length: n }, function (_, i) { return p.h[o + i]; }).every(Number.isInteger);
}) && p.k.every(function (k) { return KR.every(function (_a) {
    var _b = __read(_a, 2), o = _b[0], n = _b[1];
    return Array.from({ length: n }, function (_, i) { return k[o + i]; }).every(Number.isInteger);
}); }); };
var SM = function (v) { return Math.round(44.1 * v); }, le = function (v) { return [v & 255, v >> 8 & 255]; }, gq = function (g) { return Math.round(g * 32767) & 0xFFFF; }, RT = { L: 1, R: 0, B: 3 };
function record(name, st, mv) {
    if (mv === void 0) { mv = []; }
    var fb = __spreadArray(__spreadArray([], __read(st), false), __read(mv), false).filter(function (t) { return t[1] == 'B'; }).map(function (t) { return Math.abs(t[0]); }), lim = fb.length ? Math.floor(Math.min(250, 97 / fb.reduce(function (a, b) { return a + b; }), 99.9 / Math.max.apply(Math, __spreadArray([], __read(fb), false))) + 1e-9) : 0;
    if (st.length > 27 || mv.length > 4 || (st.length > 6 && mv.length))
        throw Error(name + ' does not fit');
    var many = [1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29], o = __spreadArray([], __read((name + '        ').slice(0, 8)), false).map(function (x) { return x.charCodeAt(); });
    o.push(lim, st.length, mv.length);
    st.forEach(function (_a, i) {
        var _b = __read(_a, 3), g = _b[0], r = _b[1], d = _b[2];
        d = SM(d);
        if (d < 2 || d > 65535)
            throw Error(name + ': delay');
        o.push.apply(o, __spreadArray(__spreadArray([st.length > 6 ? many[i] : 12 + 2 * i], __read(le(gq(g) & 0xFFFC | RT[r])), false), __read(le(d)), false));
    });
    mv.forEach(function (_a, i) {
        var _b = __read(_a, 6), g = _b[0], r = _b[1], m = _b[2], d = _b[3], hz = _b[4], ph = _b[5];
        return o.push.apply(o, __spreadArray(__spreadArray(__spreadArray(__spreadArray(__spreadArray([1 + 2 * i, 2 + 2 * i, RT[r]], __read(le(gq(g))), false), __read(le(SM(m))), false), __read(le(SM(d))), false), __read(le(Math.round(65536 * hz / (2e6 / 4087)))), false), __read(le(Math.trunc(ph / 360 * 65536) & 0xFFFF)), false));
    });
    return o;
}
var ring = function (l, r, ms, v0) {
    if (v0 === void 0) { v0 = .5; }
    var f = function (ns, s) {
        var e_3, _a;
        var g = {};
        try {
            for (var ns_1 = __values(ns), ns_1_1 = ns_1.next(); !ns_1_1.done; ns_1_1 = ns_1.next()) {
                var n = ns_1_1.value;
                for (var k = 1; k <= n; k++) {
                    var d = SM(ms * k / n);
                    g[d] = (g[d] || 0) + v0 / n;
                }
            }
        }
        catch (e_3_1) { e_3 = { error: e_3_1 }; }
        finally {
            try {
                if (ns_1_1 && !ns_1_1.done && (_a = ns_1.return)) _a.call(ns_1);
            }
            finally { if (e_3) throw e_3.error; }
        }
        return Object.entries(g).map(function (_a) {
            var _b = __read(_a, 2), d = _b[0], v = _b[1];
            return [v, s, d / 44.1];
        });
    }, T = SM(ms);
    return __spreadArray(__spreadArray(__spreadArray([], __read(f(l, 'L')), false), __read(f(r, 'R')), false), [[.23, 'B', (T - 1) / 44.1], [.46, 'B', T / 44.1], [.23, 'B', (T + 1) / 44.1]], false);
};
var spray = function (n, a, b, g, seed) { var u = function () { return (seed = (seed * 1103515245 + 12345) % 2147483648) / 2147483648; }, o = []; for (var i = 0; i < n; i++) {
    var x = (i + .1 + .8 * u()) / n;
    o.push([g(x) * (u() < .35 ? -1 : 1), i % 2 ? 'R' : 'L', a + (b - a) * x]);
} return o; };
var C3 = 1000 / 130.81;
var LIB = [['MINOR', 'Rings C, E flat and G', ring([10], [12], 10 * C3, .85)], ['SEVENTH', 'Rings a C7 chord', ring([4, 6], [5, 7], 4 * C3)], ['SUS4', 'Rings C, F and G', ring([6, 8], [9], 6 * C3, .85)], ['POWER', 'Rings C and G, for riffs', ring([2, 4], [3], 2 * C3)],
    ['TUNNEL', 'A low C that hums on', [[.45, 'L', 4 * C3], [.45, 'R', 4 * C3 + .4], [.94, 'B', 4 * C3]]], ['METAL', 'Clangs like a pipe', [[.45, 'L', 3.1], [.45, 'R', 4.3], [.31, 'B', 3.1], [-.31, 'B', 4.3], [.32, 'B', 5.9]]],
    ['DOTTED', 'Echo between the beats', [[.6, 'L', 375], [.6, 'R', 500], [.45, 'B', 375]]], ['TRIPLET', 'Three to a beat', [[.6, 'L', 167], [.5, 'R', 333], [.42, 'L', 500], [.5, 'B', 500]]],
    ['SCATTER', 'Echoes thrown around the room', spray(26, 60, 1150, function (x) { return .62 * Math.exp(-2.2 * x); }, 7)], ['INHALE', 'Swells up, then stops', spray(26, 15, 420, function (x) { return .06 + .42 * x * x; }, 3)],
    ['CAVE', 'Big, dark and slow', __spreadArray(__spreadArray([], __read(spray(24, 40, 700, function (x) { return .34 * Math.exp(-1.6 * x); }, 11)), false), [[.16, 'B', 561], [.32, 'B', 561.03], [.16, 'B', 561.05]], false)], ['DOUBLER', 'Two of you, left and right', [], [[.65, 'L', 14, .35, .31, 0], [.65, 'R', 23, .35, .23, 140]]],
    ['SEASICK', 'Slow and very out of tune', [], [[.7, 'L', 20, 8, .12, 0], [.7, 'R', 24, 8, .1, 120]]], ['WARBLE', 'A fast shake, like a bad tape', [], [[.7, 'L', 6, .5, 1.6, 0], [-.7, 'R', 6, .5, 1.6, 90]]]].map(function (_a) {
    var _b = __read(_a, 4), n = _b[0], t = _b[1], st = _b[2], mv = _b[3];
    return ({ n: n, t: t, st: st, mv: mv || [] });
});
var nib = function (v, n) { return Array.from({ length: n }, function (_, k) { return v >> 4 * (n - 1 - k) & 15; }); }, lab = function () {
    var a = [];
    for (var _i = 0; _i < arguments.length; _i++) {
        a[_i] = arguments[_i];
    }
    return __spreadArray(__spreadArray([0xF0, 0x7D, 0x53], __read(a), false), [0xF7], false);
};
var poke = function (at, b) { var o = []; for (var i = 0; i < b.length; i += 48) {
    var p = b.slice(i, i + 48);
    o.push(lab.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([3], __read(nib(0x4000, 4)), false), __read(nib(at + i, 4)), false), __read(nib(p.length, 2)), false), __read(p.flatMap(function (x) { return nib(x, 2); })), false)), peek(at + i, p.length));
} return o; }, peek = function (at, n) { return lab.apply(void 0, __spreadArray(__spreadArray(__spreadArray([4], __read(nib(0x4000, 4)), false), __read(nib(at, 4)), false), __read(nib(n, 2)), false)); };
var heard = function (m, code) { if (m[1] != 0x7D || m[3] != code)
    throw Error('A wrong answer'); var d = m.slice(4, -1); return Array.from({ length: d.length >> 1 }, function (_, i) { return d[2 * i] << 4 | d[2 * i + 1]; }); };
var $ = function (i) { return document.getElementById(i); }, say = function (t, bad) { $('s').textContent = t; $('s').className = bad ? 'bad' : ''; };
var ch = 0, was, now, item = 0, busy = 0, want = {}, gen = 0;
var copy = function (o) { return JSON.parse(JSON.stringify(o)); };
var line = Promise.resolve();
var ask = function (ms) { return line = line.catch(function () { return 0; }).then(function () { return __awaiter(void 0, void 0, void 0, function () {
    var r, _loop_1, i, r_1, r_1_1, m;
    var e_4, _a;
    return __generator(this, function (_b) {
        switch (_b.label) {
            case 0:
                r = [];
                _loop_1 = function (i) {
                    var p, c, t, a, x, e_5, s;
                    return __generator(this, function (_c) {
                        switch (_c.label) {
                            case 0:
                                p = ms.slice(i, i + 24);
                                c = new AbortController(), t = setTimeout(function () { return c.abort(); }, 15000);
                                a = void 0, x = void 0;
                                _c.label = 1;
                            case 1:
                                _c.trys.push([1, 4, 5, 6]);
                                return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: toHex(p.flat()), signal: c.signal })];
                            case 2:
                                a = _c.sent();
                                return [4, a.text()];
                            case 3:
                                x = _c.sent();
                                return [3, 6];
                            case 4:
                                e_5 = _c.sent();
                                throw Error('The panel is gone');
                            case 5:
                                clearTimeout(t);
                                return [7];
                            case 6:
                                if (!a.ok)
                                    throw Error(x);
                                s = split(fromHex(x));
                                if (s.length != p.length)
                                    throw Error('An answer is missing');
                                r.push.apply(r, __spreadArray([], __read(s), false));
                                return [2];
                        }
                    });
                };
                i = 0;
                _b.label = 1;
            case 1:
                if (!(i < ms.length)) return [3, 4];
                return [5, _loop_1(i)];
            case 2:
                _b.sent();
                _b.label = 3;
            case 3:
                i += 24;
                return [3, 1];
            case 4:
                try {
                    for (r_1 = __values(r), r_1_1 = r_1.next(); !r_1_1.done; r_1_1 = r_1.next()) {
                        m = r_1_1.value;
                        if (m[3] == 0x16 && m[5])
                            throw Error('The S2000 said no. Was the program deleted? Reload the page.');
                    }
                }
                catch (e_4_1) { e_4 = { error: e_4_1 }; }
                finally {
                    try {
                        if (r_1_1 && !r_1_1.done && (_a = r_1.return)) _a.call(r_1);
                    }
                    finally { if (e_4) throw e_4.error; }
                }
                return [2, r];
        }
    });
}); }); };
function read(i) {
    return __awaiter(this, void 0, void 0, function () {
        var a, s, n, q, k, KR_1, KR_1_1, _a, o, c, b, _loop_2, k;
        var e_6, _b;
        return __generator(this, function (_c) {
            switch (_c.label) {
                case 0: return [4, ask(__spreadArray([], __read(HR.map(function (_a) {
                        var _b = __read(_a, 2), o = _b[0], n = _b[1];
                        return part(ch, 0x27, i, 0, o, n);
                    })), false))];
                case 1:
                    a = _c.sent(), s = { h: {}, k: [] };
                    HR.forEach(function (_a, j) {
                        var _b = __read(_a, 2), o = _b[0], n = _b[1];
                        return piece(a[j], n).forEach(function (v, x) { return s.h[o + x] = v; });
                    });
                    n = s.h[42], q = [];
                    for (k = 0; k < n; k++)
                        try {
                            for (KR_1 = (e_6 = void 0, __values(KR)), KR_1_1 = KR_1.next(); !KR_1_1.done; KR_1_1 = KR_1.next()) {
                                _a = __read(KR_1_1.value, 2), o = _a[0], c = _a[1];
                                q.push(part(ch, 0x29, i, k, o, c));
                            }
                        }
                        catch (e_6_1) { e_6 = { error: e_6_1 }; }
                        finally {
                            try {
                                if (KR_1_1 && !KR_1_1.done && (_b = KR_1.return)) _b.call(KR_1);
                            }
                            finally { if (e_6) throw e_6.error; }
                        }
                    return [4, ask(q)];
                case 2:
                    b = _c.sent();
                    _loop_2 = function (k) {
                        s.k[k] = {};
                        KR.forEach(function (_a, j) {
                            var _b = __read(_a, 2), o = _b[0], c = _b[1];
                            return piece(b[k * KR.length + j], c).forEach(function (v, x) { return s.k[k][o + x] = v; });
                        });
                    };
                    for (k = 0; k < n; k++) {
                        _loop_2(k);
                    }
                    return [2, s];
            }
        });
    });
}
var kg = function () { return +$('g').value; }, val = function (s, f) { return sgn(f[2] == 'h' ? s.h[f[3]] : s.k[Math.max(0, kg())][f[3]], f); }, sign = function (v, f) { return f[4] < 0 && v > 0 ? '+' + v : '' + v; };
function show() {
    F.forEach(function (f, i) { var r = $('r' + i), v = val(now, f); if (want[i] === undefined)
        r.value = v; r.nextSibling.value = sign(+r.value, f); r.parentNode.classList.toggle('new', +r.value != val(was, f)); r.disabled = 0; });
    $('u').disabled = !undo(0, 0, was, now).length;
    $('w').disabled = $('m').disabled = 0;
}
var h = '';
F.forEach(function (f, i) { if (!i || F[i - 1][0] != f[0])
    h += "<h2>".concat(f[0], "</h2>"); h += "<div class=f><label for=r".concat(i, ">").concat(f[1], "</label><input type=range id=r").concat(i, " min=").concat(f[4], " max=").concat(f[5], " disabled><output></output></div>"); });
$('f').innerHTML = h;
function pump() {
    return __awaiter(this, void 0, void 0, function () {
        var mine, i, v, before, m, e_7, e_8;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    if (busy)
                        return [2];
                    busy = 1;
                    mine = gen;
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 9, 10, 11]);
                    i = void 0;
                    _a.label = 2;
                case 2:
                    if (!(mine == gen && (i = Object.keys(want)[0]) !== undefined)) return [3, 8];
                    v = want[i], before = copy(now), m = change(ch, item, was, now, F[i], v, kg());
                    if (!m.length) return [3, 6];
                    _a.label = 3;
                case 3:
                    _a.trys.push([3, 5, , 6]);
                    return [4, ask(m)];
                case 4:
                    _a.sent();
                    return [3, 6];
                case 5:
                    e_7 = _a.sent();
                    now = before;
                    throw e_7;
                case 6:
                    if (want[i] === v)
                        delete want[i];
                    if (mine == gen)
                        show();
                    _a.label = 7;
                case 7: return [3, 2];
                case 8:
                    if (mine == gen && was)
                        say('You hear a change on the next note. Nothing is saved to disk.');
                    return [3, 11];
                case 9:
                    e_8 = _a.sent();
                    if (mine == gen) {
                        want = {};
                        say(e_8.message, 1);
                        open(1);
                    }
                    return [3, 11];
                case 10:
                    busy = 0;
                    if (Object.keys(want).length)
                        pump();
                    return [7];
                case 11: return [2];
            }
        });
    });
}
F.forEach(function (f, i) { return $('r' + i).oninput = function () { want[i] = +$('r' + i).value; $('r' + i).nextSibling.value = sign(want[i], f); pump(); }; });
function open(quiet) {
    return __awaiter(this, void 0, void 0, function () {
        var mine, s, e_9;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    mine = ++gen;
                    want = {};
                    item = +$('p').value;
                    keep('prog', $('p').selectedOptions[0].text);
                    F.forEach(function (_, i) { return $('r' + i).disabled = 1; });
                    $('u').disabled = $('g').disabled = $('w').disabled = $('m').disabled = 1;
                    picked('');
                    if (!quiet)
                        say('Reading the sound...');
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 3, , 4]);
                    return [4, read(item)];
                case 2:
                    s = _b.sent();
                    if (mine != gen)
                        return [2];
                    if (!s.k.length)
                        throw Error('This program has no keygroups.');
                    was = s;
                    now = copy(s);
                    (_a = $('g')).replaceChildren.apply(_a, __spreadArray([new Option(s.k.length > 1 ? "All ".concat(s.k.length, " keygroups") : '1 keygroup', -1)], __read((s.k.length > 1 ? s.k.map(function (_, i) { return new Option('Only keygroup ' + (i + 1), i); }) : [])), false));
                    $('g').disabled = s.k.length < 2;
                    show();
                    if (!quiet)
                        say('Select the same program on the S2000 to hear it.');
                    return [3, 4];
                case 3:
                    e_9 = _b.sent();
                    if (mine == gen)
                        say(e_9.message, 1);
                    return [3, 4];
                case 4: return [2];
            }
        });
    });
}
var keep = function (k, v) { try {
    return v === undefined ? localStorage[k] : localStorage[k] = v;
}
catch (e) { } };
$('p').onchange = function () { return open(); };
$('g').onchange = function () { return show(); };
$('u').onclick = function () { return __awaiter(void 0, void 0, void 0, function () { var m, e_10; return __generator(this, function (_a) {
    switch (_a.label) {
        case 0:
            want = {};
            m = undo(ch, item, was, now);
            $('u').disabled = 1;
            _a.label = 1;
        case 1:
            _a.trys.push([1, 3, , 4]);
            return [4, ask(m)];
        case 2:
            _a.sent();
            now = copy(was);
            show();
            say('Back to how it was.');
            return [3, 4];
        case 3:
            e_10 = _a.sent();
            say(e_10.message, 1);
            open(1);
            return [3, 4];
        case 4: return [2];
    }
}); }); };
var saved = function () { try {
    var o = JSON.parse(keep('sounds') || '{}');
    return o && typeof o == 'object' ? o : {};
}
catch (e) {
    return {};
} };
function picked(n) {
    var _a;
    var l = Object.keys(saved()).sort(function (a, b) { return a.localeCompare(b); });
    (_a = $('m')).replaceChildren.apply(_a, __spreadArray([new Option(l.length ? 'Saved sounds' : 'No saved sounds', '')], __read(l.map(function (x) { return new Option(x, x); })), false));
    $('m').value = l.includes(n) ? n : '';
    var x = !!$('m').value;
    $('w').textContent = x ? 'Delete saved' : 'Save sound';
    $('w').classList.toggle('x', x);
}
$('m').onchange = function () { return __awaiter(void 0, void 0, void 0, function () {
    var n, p, mine, before, m, e_11;
    return __generator(this, function (_a) {
        switch (_a.label) {
            case 0:
                n = $('m').value;
                picked(n);
                if (!n)
                    return [2];
                p = saved()[n];
                if (!fits(p))
                    return [2, say('That saved sound is damaged.', 1)];
                want = {};
                mine = gen, before = copy(now), m = recall(ch, item, now, p);
                $('m').disabled = $('w').disabled = 1;
                _a.label = 1;
            case 1:
                _a.trys.push([1, 3, , 4]);
                return [4, ask(m)];
            case 2:
                _a.sent();
                if (mine != gen)
                    return [2];
                show();
                say(n + ' is on this program now. Undo all takes it back.');
                return [3, 4];
            case 3:
                e_11 = _a.sent();
                if (mine == gen) {
                    now = before;
                    say(e_11.message, 1);
                    open(1);
                }
                return [3, 4];
            case 4: return [2];
        }
    });
}); };
$('w').onclick = function () {
    var o = saved(), n = $('m').value;
    if (n) {
        delete o[n];
        keep('sounds', JSON.stringify(o));
        picked('');
        return say(n + ' is deleted from this phone.');
    }
    var x = prompt('Name for this sound', $('p').selectedOptions[0].text.replace(/^\d+\s+/, ''));
    x = x && x.trim().slice(0, 24);
    if (!x)
        return;
    if (x in o && !confirm('Replace ' + x + '?'))
        return;
    Object.defineProperty(o, x, { value: grab(now), enumerable: true, configurable: true, writable: true });
    var t = JSON.stringify(o);
    keep('sounds', t);
    if (keep('sounds') !== t)
        return say('This phone has no room to save it.', 1);
    picked(x);
    say(x + ' is saved on this phone.');
};
function start() {
    return __awaiter(this, void 0, void 0, function () {
        var a, e_12, l, no_1, k, e_13;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    _b.trys.push([0, 6, , 7]);
                    a = void 0;
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 3, , 4]);
                    return [4, ask([msg(ch, 2)])];
                case 2:
                    a = _b.sent();
                    return [3, 4];
                case 3:
                    e_12 = _b.sent();
                    throw /No answer/.test(e_12.message) ? Error('The S2000 is there, but SysEx gets no answer. Set its exclusive channel to 1 in GLOBAL.') : e_12;
                case 4:
                    l = names(a[0]);
                    if (!l.length)
                        throw Error('No programs in memory yet. Load a sound first.');
                    return [4, ask(l.map(function (_, i) { return part(ch, 0x27, i, 0, 15, 1); }))];
                case 5:
                    no_1 = (_b.sent()).map(function (m) { return piece(m, 1)[0] + 1; });
                    (_a = $('p')).replaceChildren.apply(_a, __spreadArray([], __read(l.map(function (n, i) { return new Option(no_1[i] + '  ' + n, i); })), false));
                    k = __spreadArray([], __read($('p').options), false).findIndex(function (o) { return o.text == keep('prog'); });
                    $('p').value = Math.max(0, k);
                    $('p').disabled = 0;
                    open();
                    return [3, 7];
                case 6:
                    e_13 = _b.sent();
                    say(e_13.message + ' Trying again.', 1);
                    setTimeout(start, 3000);
                    return [3, 7];
                case 7: return [2];
            }
        });
    });
}
var X = [['Effect', 'Wet', 103, 3, 0, 99], ['Effect', 'Time', 104, 8, 25, 200], ['Effect', 'Feedback', 105, 4, 0, 'fb'], ['Effect', 'Speed', 106, 10, 10, 400], ['Effect', 'Input', 107, 6, 0, 99], ['Effect', 'Wild', 108, 7, 0, 0],
    ['Backwards', 'Level', 26, 18], ['Backwards', 'Length', 27, 19], ['Backwards', 'Repeats', 28, 20], ['Backwards', 'Octave up', 29, 21, 0, 0],
    ['Analog drift', 'Drift', 20, 12], ['Analog drift', 'Drift speed', 21, 13], ['Analog drift', 'Detune', 22, 14], ['Filter LFO', 'Depth', 23, 15], ['Filter LFO', 'Speed', 24, 16], ['Filter LFO', 'Spread', 25, 17]];
var xst = null, xnames = null, hot = 0, tab = 's', xread = 0;
var cc = {}, xsay = function (t, b) { $('xs').textContent = t; $('xs').className = b ? 'bad' : ''; };
var xhi = function (f) { return f[5] == 'fb' ? (xst ? xst[5] : 0) : f[5] === undefined ? 127 : f[5]; }, xlo = function (f) { return f[4] || 0; }, xraw = function (f) { return f[2] == 104 || f[2] == 106 ? xst[f[3]] | xst[f[3] + 1] << 8 : xst[f[3]]; };
var xval = function (f, p) { return xlo(f) + Math.floor(p * (xhi(f) - xlo(f)) / 127); }, xpos = function (f, v) { return xhi(f) > xlo(f) ? Math.min(127, Math.max(0, Math.ceil((v - xlo(f)) * 127 / (xhi(f) - xlo(f))))) : 0; };
h = '';
X.forEach(function (f, i) { if (!i || X[i - 1][0] != f[0])
    h += "<h2>".concat(f[0], "</h2>"); h += f[5] === 0 ? "<div class=f><span>".concat(f[1], "</span><button id=x").concat(i, " aria-pressed=false aria-label=\"").concat(f[1], "\" disabled>Off</button></div>") : "<div class=f><label for=x".concat(i, ">").concat(f[1], "</label><input type=range id=x").concat(i, " min=0 max=127 disabled><output></output></div>"); });
$('xf').innerHTML = h;
var xon = function (i, v) { $('x' + i).setAttribute('aria-pressed', !!v); $('x' + i).textContent = v ? 'On' : 'Off'; };
function xshow() { var dr = xnames && xnames[xst[1]] == 'DRIVE'; X.forEach(function (f, i) { if (f[2] == 106) {
    var l = document.querySelector('label[for=x' + i + ']');
    if (l)
        l.textContent = dr ? 'Blend' : f[1];
} var e = $('x' + i), v = xraw(f); if (f[5] === 0) {
    e.disabled = 0;
    return xon(i, f[2] == 108 ? v : v > 63);
} e.disabled = xhi(f) == 0; e.value = xpos(f, v); e.nextSibling.value = xhi(f) ? v : 'none'; }); $('xt').value = xst[1]; }
function xget(n) {
    return __awaiter(this, void 0, void 0, function () { var r, t, b; return __generator(this, function (_a) {
        switch (_a.label) {
            case 0: return [4, fetch('/fx?n=' + n)];
            case 1:
                r = _a.sent();
                return [4, r.text()];
            case 2:
                t = _a.sent();
                if (!r.ok)
                    throw Error(t);
                b = fromHex(t);
                if (b[0] != 70)
                    throw Error(b[0] ? 'The effect needs Rosetta 0.37 on the S2000.' : 'The S2000 is still starting.');
                return [2, b];
        }
    }); });
}
function xload() {
    return __awaiter(this, void 0, void 0, function () {
        var b_2, l, i, b, e_14;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    if (xread)
                        return [2];
                    xread = 1;
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 5, 6, 7]);
                    if (!!xnames) return [3, 3];
                    return [4, xget('all')];
                case 2:
                    b_2 = _b.sent(), l = [];
                    for (i = 0; i < b_2.length; i += 36)
                        l.push(String.fromCharCode.apply(String, __spreadArray([], __read(b_2.slice(i + 23, i + 31)), false)).trim());
                    if (l.length != b_2[2])
                        throw Error('The answer was cut short');
                    xnames = l;
                    (_a = $('xt')).replaceChildren.apply(_a, __spreadArray([], __read(l.map(function (n, i) { return new Option(i ? n : 'No effect', i); })), false));
                    $('xt').disabled = 0;
                    _b.label = 3;
                case 3: return [4, xget(0)];
                case 4:
                    b = _b.sent();
                    if (Date.now() - hot > 600 && !Object.keys(cc).length) {
                        xst = b;
                        xshow();
                        xsay('You hear it right away, on every program.');
                    }
                    return [3, 7];
                case 5:
                    e_14 = _b.sent();
                    xnames = xst = null;
                    $('xt').disabled = 1;
                    X.forEach(function (f, i) { return $('x' + i).disabled = 1; });
                    xsay(e_14.message + ' Trying again.', 1);
                    return [3, 7];
                case 6:
                    xread = 0;
                    return [7];
                case 7: return [2];
            }
        });
    });
}
setInterval(function () { if (tab == 'x' && !document.hidden)
    xload(); }, 1200);
setInterval(function () {
    var e_15, _a;
    try {
        for (var _b = __values(Object.keys(cc)), _c = _b.next(); !_c.done; _c = _b.next()) {
            var c = _c.value;
            if (!ws || ws.readyState != 1)
                return xsay('Not connected to the panel.', 1);
            tx(0xB0, +c, cc[c]);
            delete cc[c];
        }
    }
    catch (e_15_1) { e_15 = { error: e_15_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_15) throw e_15.error; }
    }
}, 30);
X.forEach(function (f, i) { var e = $('x' + i), go = function (p) { hot = Date.now(); cc[f[2]] = p; }; if (f[5] === 0)
    e.onclick = function () { var v = e.getAttribute('aria-pressed') != 'true'; xon(i, v); go(v ? 127 : 0); };
else
    e.oninput = function () { e.nextSibling.value = xval(f, +e.value); go(+e.value); }; });
$('xt').onchange = function () { hot = Date.now(); cc[102] = Math.ceil($('xt').value * 128 / xnames.length); };
$('gl').classList.add('two');
var gsay = function (t, b) { $('gs').textContent = t; $('gs').style.color = b ? '#ff9b8a' : '#9d97b8'; };
function labs(ms) {
    return __awaiter(this, void 0, void 0, function () { var c, t, a, x, e_16; return __generator(this, function (_a) {
        switch (_a.label) {
            case 0:
                c = new AbortController(), t = setTimeout(function () { return c.abort(); }, 15000);
                _a.label = 1;
            case 1:
                _a.trys.push([1, 4, 5, 6]);
                return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: toHex(ms.flat()), signal: c.signal })];
            case 2:
                a = _a.sent();
                return [4, a.text()];
            case 3:
                x = _a.sent();
                return [3, 6];
            case 4:
                e_16 = _a.sent();
                throw Error('The panel is gone');
            case 5:
                clearTimeout(t);
                return [7];
            case 6:
                if (!a.ok)
                    throw Error(x);
                return [2, split(fromHex(x))];
        }
    }); });
}
var put2 = function (at, b) { return __awaiter(void 0, void 0, void 0, function () { var g; return __generator(this, function (_a) {
    switch (_a.label) {
        case 0: return [4, labs(poke(at, b))];
        case 1:
            g = (_a.sent()).flatMap(function (m) { return heard(m, 0x44).slice(4); });
            if (g.length != b.length || g.some(function (v, i) { return v != b[i]; }))
                throw Error('It did not arrive whole. Try again.');
            return [2];
    }
}); }); };
function guest(e) {
    return __awaiter(this, void 0, void 0, function () {
        var all, v, _a, h_1, base, ng, len, st, N, on, r, _b, last, s, at, x_1;
        return __generator(this, function (_c) {
            switch (_c.label) {
                case 0:
                    all = __spreadArray([], __read($('gl').children), false);
                    all.forEach(function (b) { return b.disabled = 1; });
                    _c.label = 1;
                case 1:
                    _c.trys.push([1, 10, 11, 12]);
                    gsay('Sending ' + e.n + '...');
                    _a = heard;
                    return [4, labs([lab(5)])];
                case 2:
                    v = _a.apply(void 0, [(_c.sent())[0], 0x45]);
                    if ((v[0] << 8 | v[1]) < 0x47)
                        throw Error('This needs Rosetta 0.47 on the S2000.');
                    _b = heard;
                    return [4, labs([peek(0x4B, 4)])];
                case 3:
                    h_1 = _b.apply(void 0, [(_c.sent())[0], 0x44]).slice(4), base = h_1[0] | h_1[1] << 8, ng = h_1[2], len = h_1[3];
                    return [4, xget(0)];
                case 4:
                    st = _c.sent(), N = st[2], on = st[1], r = record(e.n, e.st, e.mv);
                    if (ng < 1 || ng > 8 || r.length > len)
                        throw Error('No room for it.');
                    last = +(keep('slot') || 0), s = (last + 1) % ng;
                    if (N - ng + s == on)
                        s = (s + 1) % ng;
                    if (N - ng + s == on)
                        throw Error('Pick another effect first.');
                    at = base + 5 * ng + s * len;
                    return [4, put2(at + 9, [0, 0])];
                case 5:
                    _c.sent();
                    return [4, put2(at + 11, r.slice(11))];
                case 6:
                    _c.sent();
                    return [4, put2(at, r.slice(0, 9))];
                case 7:
                    _c.sent();
                    return [4, put2(base + 5 * s, __spreadArray([], __read((e.n + '     ').slice(0, 5)), false).map(function (x) { return x.charCodeAt(); }))];
                case 8:
                    _c.sent();
                    return [4, put2(at + 9, r.slice(9, 11))];
                case 9:
                    _c.sent();
                    keep('slot', s);
                    hot = Date.now();
                    cc[102] = Math.ceil((N - ng + s) * 128 / N);
                    xnames = null;
                    gsay(e.n + ' is on. It stays in the list until the S2000 is switched off.');
                    setTimeout(xload, 700);
                    return [3, 12];
                case 10:
                    x_1 = _c.sent();
                    gsay(x_1.message, 1);
                    return [3, 12];
                case 11:
                    all.forEach(function (b) { return b.disabled = 0; });
                    return [7];
                case 12: return [2];
            }
        });
    });
}
LIB.forEach(function (e) { var b = document.createElement('button'); b.innerHTML = "".concat(e.n, "<br><small style=\"font-weight:500;color:#3a3d41\">").concat(e.t, "</small>"); b.onclick = function () { return guest(e); }; $('gl').append(b); });
function show2(t) { tab = t; keep('tab', t); $('snd').hidden = t != 's'; $('fx').hidden = t != 'x'; $('ts').setAttribute('aria-pressed', t == 's'); $('tx').setAttribute('aria-pressed', t == 'x'); if (t == 'x')
    xload(); }
$('ts').onclick = function () { return show2('s'); };
$('tx').onclick = function () { return show2('x'); };
var ws;
var held = {}, mc = function () { return Math.max(0, Math.min(15, +(keep('ch') || 0))); }, tx = function (s, n, v) { if (ws && ws.readyState == 1)
    ws.send(new Uint8Array([s | mc(), n, v])); };
(function go() { try {
    ws = new WebSocket('ws://' + location.hostname + ':81/');
    ws.onclose = function () { return setTimeout(go, 1500); };
}
catch (e) { } })();
['C', 'D', 'E', 'F', 'G', 'A', 'B', 'C'].forEach(function (t, i) {
    var b = document.createElement('button'), n = 60 + [0, 2, 4, 5, 7, 9, 11, 12][i];
    b.textContent = t;
    $('k').append(b);
    var off = function () { if (held[i]) {
        held[i] = 0;
        tx(0x80, n, 0);
        b.classList.remove('d');
    } };
    b.onpointerdown = function (e) { e.preventDefault(); b.setPointerCapture(e.pointerId); held[i] = 1; tx(0x90, n, 100); b.classList.add('d'); };
    b.onpointerup = b.onpointercancel = off;
    addEventListener('blur', off);
});
$('k').oncontextmenu = function (e) { return e.preventDefault(); };
if (keep('tab') == 'x')
    show2('x');
start();
</script><script src=/rs.js></script></html>)WKNOB";
static const char WEB_SPACE[] PROGMEM = R"WSPAC(<!doctype html><html lang=en><meta charset=utf-8><script>window.__TA=["#sp"];window.__AR=[["#sp",1]];window.__GF=[[".r5","",[1,1,1,1,1],6],[".r4","",[1,1,1,1],6],[".r3","",[1,1,1],6],[".r2","",[1,1],6],[".r6","",[1,1,1,1,1,1],6]];(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#101418"><title>S2000 space</title>
<style>*{box-sizing:border-box;-webkit-user-select:none;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
body{margin:0 auto;padding:12px 12px 60px;background:#101418;color:#e8eef2;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:560px}
header{display:flex;align-items:center;justify-content:space-between;margin-bottom:8px}
#rsb{margin:0 14px 0 auto}
h1{font-size:20px;margin:0}
a{color:#8fd3b6;padding:10px 0}
button,select{font:inherit;color:inherit;border:0;border-radius:7px;background:#243038;padding:10px 6px;min-height:46px}
button.l{background:#2f9e74;color:#fff}
button.rec.l{background:#d94b3d}
button:focus-visible,select:focus-visible{outline:2px solid #fff;outline-offset:2px}
.row{display:grid;gap:6px;margin-bottom:8px}
.r5{grid-template-columns:repeat(5,1fr)}
.r4{grid-template-columns:repeat(4,1fr)}
.r3{grid-template-columns:repeat(3,1fr)}
.r2{grid-template-columns:1fr 1fr}
.r6{grid-template-columns:repeat(6,1fr)}
#sp{display:block;width:100%;aspect-ratio:1;border-radius:50%;touch-action:none;background:radial-gradient(circle,#1b2a24 0,#121c19 60%,#0c1210 100%);margin:4px 0 10px}
.zoo button{font-size:24px;padding:4px}
.places button{font-size:11px;padding:4px 2px;letter-spacing:.3px}
.zoo button small{display:block;font-size:10px;letter-spacing:.5px}
#ed{background:#18222a;border-radius:9px;padding:10px;margin-bottom:8px}
#ed[hidden]{display:none}
#ed h2{font-size:15px;margin:0 0 6px}
.f{display:grid;grid-template-columns:86px 1fr 40px;gap:8px;align-items:center;min-height:40px}
.f output{text-align:right}
input[type=range]{width:100%;accent-color:#2f9e74}
#say{color:#9fb3bf;min-height:22px;margin:4px 0 8px}
#say.bad{color:#ff9b8a}
small{color:#9fb3bf;font-weight:500}
@supports not (display:grid){
.row{display:block;display:block;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.row>*+*{margin-top:6px}
.r5{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r5>*:nth-child(5n+1){width:calc((100% - 24px) * 0.2);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r5>*:nth-child(5n+2){width:calc((100% - 24px) * 0.2);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r5>*:nth-child(5n+3){width:calc((100% - 24px) * 0.2);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r5>*:nth-child(5n+4){width:calc((100% - 24px) * 0.2);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r5>*:nth-child(5n+5){width:calc((100% - 24px) * 0.2);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r5>*:nth-child(n+6){margin-top:6px}
.r4{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r4>*:nth-child(4n+1){width:calc((100% - 18px) * 0.25);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r4>*:nth-child(4n+2){width:calc((100% - 18px) * 0.25);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r4>*:nth-child(4n+3){width:calc((100% - 18px) * 0.25);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r4>*:nth-child(4n+4){width:calc((100% - 18px) * 0.25);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r4>*:nth-child(n+5){margin-top:6px}
.r3{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r3>*:nth-child(3n+1){width:calc((100% - 12px) * 0.33333);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r3>*:nth-child(3n+2){width:calc((100% - 12px) * 0.33333);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r3>*:nth-child(3n+3){width:calc((100% - 12px) * 0.33333);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r3>*:nth-child(n+4){margin-top:6px}
.r2{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r2>*:nth-child(2n+1){width:calc((100% - 6px) * 0.5);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r2>*:nth-child(2n+2){width:calc((100% - 6px) * 0.5);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r2>*:nth-child(n+3){margin-top:6px}
.r6{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r6>*:nth-child(6n+1){width:calc((100% - 30px) * 0.16667);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(6n+2){width:calc((100% - 30px) * 0.16667);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(6n+3){width:calc((100% - 30px) * 0.16667);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(6n+4){width:calc((100% - 30px) * 0.16667);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(6n+5){width:calc((100% - 30px) * 0.16667);-webkit-flex:none;flex:none;margin-right:6px;margin-top:0;margin-left:0}
.r6>*:nth-child(6n+6){width:calc((100% - 30px) * 0.16667);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r6>*:nth-child(n+7){margin-top:6px}
.f{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap;-webkit-align-items:center;align-items:center}
.f>*:nth-child(3n+1){width:86px;-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.f>*:nth-child(3n+2){width:calc((100% - 142px) * 1);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.f>*:nth-child(3n+3){width:40px;-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.f>*:nth-child(n+4){margin-top:8px}}</style>
<header><h1>SPACE</h1><span id=rsslot></span><a href="/">Back to the pads</a></header>
<p id=say role=status>Pick an animal, then tap the circle to put it there.</p>
<div class="row r5 zoo" role=group aria-label="Animals"><button data-a=cricket>&#x1F997;<small>CRICKET</small></button><button data-a=frog>&#x1F438;<small>FROG</small></button><button data-a=owl>&#x1F989;<small>OWL</small></button><button data-a=bird>&#x1F426;<small>BIRD</small></button><button data-a=drip>&#x1F4A7;<small>DRIP</small></button></div>
<div class="row r6 zoo" role=group aria-label="Things that move"><button data-a=car>&#x1F697;<small>CAR</small></button><button data-a=train>&#x1F682;<small>TRAIN</small></button><button data-a=plane>&#x2708;&#xFE0F;<small>PLANE</small></button><button data-a=dragon>&#x1F409;<small>DRAGON</small></button><button data-a=whale>&#x1F40B;<small>WHALE</small></button><button data-a=saw>&#x1FA9A;<small>CHAINSAW</small></button></div>
<canvas id=sp width=600 height=600 aria-label="You in the middle, the animals around you. Up is in front of you."></canvas>
<h2 style="font-size:15px;margin:6px 0">WHERE YOU ARE</h2>
<div class="row r5 places" id=pl role=group aria-label=Places></div>
<div class=f><span>Room size</span><input type=range id=rs min=0 max=100 aria-label="Room size"><output id=rso></output></div>
<div class=f><span>Damping</span><input type=range id=rd min=0 max=100 aria-label=Damping><output id=rdo></output></div>
<div class="row r3"><button id=go>PLAY</button><button id=rec class=rec aria-pressed=false>REC PATH</button><button id=hush>ALL QUIET</button></div>
<div id=ed hidden><h2 id=en></h2>
 <div class=f><span>Channel</span><select id=ech aria-label=Channel></select><span></span></div>
 <div class=f><span>Pitch</span><input type=range id=ep min=-24 max=24 aria-label=Pitch><output id=epo></output></div>
 <div class=f><span>Loud</span><input type=range id=ev min=10 max=127 aria-label=Loudness><output id=evo></output></div>
 <div class=f><span id=ebl>Busy</span><input type=range id=eb min=10 max=300 aria-label="How often it calls, or how fast it goes"><output id=ebo></output></div>
 <div class=f id=mrow><span>Sound</span><select id=mpg aria-label="Its sound on the S2000"></select><span></span></div>
 <div class="row r4" style="margin:6px 0 0"><button id=ew aria-pressed=false>WANDER</button><button id=ef aria-pressed=false>FLY BY</button><button id=ec>STOP PATH</button><button id=ex>REMOVE</button></div></div>
<div class="row r4" role=group aria-label=Scenes><button data-s=0>SCENE 1</button><button data-s=1>SCENE 2</button><button data-s=2>SCENE 3</button><button data-s=3>SCENE 4</button></div>
<div class="row r2"><button id=sv>SAVE TO SCENE</button><button id=help>HOW</button></div>
<h2 style="font-size:15px;margin:10px 0 6px">SOUNDS ON THE S2000</h2>
<div class=f><span>Animals</span><select id=apg aria-label="The animals' sound"><option>Asking the S2000...</option></select><span></span></div>
<div class="row r2"><button id=setup>SET UP SOUNDS</button><button id=give>GIVE MY SOUNDS BACK</button></div>
<p><small>The animals share one sound (RS SINE: crickets, birds, drips). Each thing that moves gets its own channel and sound (car RS SAW, dragon WILD GROWL...): SET UP SOUNDS puts them together on the S2000 as program 100, GIVE MY SOUNDS BACK undoes it (a power-off does too). Moving things glide left and right, get quieter far away and bend as they pass (Doppler). Up is in front of you;
behind you is only quieter, stereo can't do more (headphones help). It plays while this page is open and the phone is awake.<br>
A place sets the S2000's effect for everything it plays, and stays after you leave. Damping darkens the animals' channels; STOP and ALL QUIET give them their own filter back.</small></p>
<script>var __assign = (this && this.__assign) || function () {
    __assign = Object.assign || function(t) {
        for (var s, i = 1, n = arguments.length; i < n; i++) {
            s = arguments[i];
            for (var p in s) if (Object.prototype.hasOwnProperty.call(s, p))
                t[p] = s[p];
        }
        return t;
    };
    return __assign.apply(this, arguments);
};
var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var $ = function (i) { return document.getElementById(i); }, all = function (s) { return __spreadArray([], __read(document.querySelectorAll(s)), false); }, R = Math.random, keep = function (k, v) { try {
    if (v === undefined)
        return localStorage[k];
    localStorage[k] = v;
}
catch (e) { } };
var ws, up = 0;
(function go() { try {
    ws = new WebSocket('ws://' + location.hostname + ':81/');
    ws.binaryType = 'arraybuffer';
    ws.onopen = function () { up = 1; say(playing ? 'Playing.' : 'Connected. Press PLAY.'); };
    ws.onclose = function () { up = 0; say('Not connected to the panel. Trying again.', 1); setTimeout(go, 1500); };
}
catch (e) { } })();
var tx = function (a, b, c) { if (ws && ws.readyState == 1)
    ws.send(new Uint8Array([a, b, c])); };
function say(t, bad) { $('say').textContent = t; $('say').classList.toggle('bad', !!bad); }
var KIND = {
    cricket: { e: "\uD83E\uDD97", note: 100, vel: .7, every: 1100, call: function () { var n = 3 + (R() * 3 | 0), o = []; for (var i = 0; i < n; i++)
            o.push([i * 55, 0, 1 - i * .08, 28]); return o; } },
    frog: { e: "\uD83D\uDC38", note: 45, vel: .9, every: 2600, call: function () { var o = []; for (var i = 0; i < 4; i++)
            o.push([i * 42, 0, .9, 22]); if (R() < .5)
            for (var i = 0; i < 3; i++)
                o.push([380 + i * 42, -2, .8, 22]); return o; } },
    owl: { e: "\uD83E\uDD89", note: 67, vel: .8, every: 7000, call: function () { return [[0, 0, .9, 420], [900, -1, .7, 170], [1150, -1, .75, 260]]; } },
    bird: { e: "\uD83D\uDC26", note: 91, vel: .75, every: 3400, call: function () { var sc = [0, 2, 4, 7, 9, 12, 14], n = 3 + (R() * 6 | 0), o = []; var t = 0; for (var i = 0; i < n; i++) {
            var d = 45 + R() * 50;
            o.push([t, sc[R() * sc.length | 0], .7 + R() * .3, d * .8]);
            t += d;
        } if (R() < .3)
            for (var i = 0; i < 6; i++)
                o.push([t + i * 35, 12 + (i & 1) * 2, .7, 28]); return o; } },
    drip: { e: "\uD83D\uDCA7", note: 86, vel: .75, every: 1500, call: function () { return [[0, (R() * 12 | 0) - 6, .6 + R() * .4, 40]]; } },
    car: { e: "\uD83D\uDE97", m: 1, notes: [36, 43], vel: .85, hint: 'RS SAW', dur: 4 }, train: { e: "\uD83D\uDE82", m: 1, notes: [31, 38, 43], vel: .9, hint: 'RS SQUARE', dur: 9, horn: [67, 71] },
    plane: { e: '\u2708\uFE0F', m: 1, notes: [40, 47, 52, 59], vel: .8, hint: 'RS SUPERSAW', dur: 10 }, dragon: { e: "\uD83D\uDC09", m: 1, notes: [36], vel: 1, hint: 'WILD GROWL', dur: 5, roar: [31, 34] },
    whale: { e: "\uD83D\uDC0B", m: 1, notes: [52], vel: .8, hint: 'RS SINE', dur: 0, song: [48, 52, 55, 57, 59, 62, 64] }, saw: { e: "\uD83E\uDE9A", m: 1, notes: [50], vel: .9, hint: 'RS SAW', dur: 0, revs: 1 }
};
var SCALE = 60, SOUND = 343;
var A = JSON.parse(keep('space') || '[]');
A.forEach(function (a) { a.t0 = 0; a.next = 0; });
var sel = -1, pick = null, playing = 0, on = 0, drag = null;
var save = function () { return keep('space', JSON.stringify(A.map(function (a) { return (__assign(__assign({}, a), { next: 0 })); }))); };
var cv = $('sp'), g = cv.getContext('2d'), W = 600, C = 300, RAD = 280;
var xy = function (e) { var r = cv.getBoundingClientRect(); return [((e.clientX - r.left) / r.width * W - C) / RAD, ((e.clientY - r.top) / r.height * W - C) / RAD]; };
var clamp = function (x, y) { var d = Math.hypot(x, y); return d > 1 ? [x / d, y / d] : [x, y]; };
function at(a, t) {
    if (!a.path || a.path.length < 2)
        return [a.x, a.y];
    var L = a.path[a.path.length - 1][0], u = ((t - a.t0) % L + L) % L;
    var i = 1;
    while (i < a.path.length - 1 && a.path[i][0] < u)
        i++;
    var p = a.path[i - 1], q = a.path[i], k = q[0] > p[0] ? (u - p[0]) / (q[0] - p[0]) : 0;
    return [p[1] + (q[1] - p[1]) * k, p[2] + (q[2] - p[2]) * k];
}
var voices = 0;
function play(a) {
    var e_1, _a;
    var k = KIND[a.k], ch = a.ch & 15;
    var _loop_1 = function (t, n, v, len) {
        setTimeout(function () {
            if (!playing || !A.includes(a) || voices > 24)
                return;
            var _a = __read(at(a, performance.now()), 2), x = _a[0], y = _a[1], d = Math.min(1, Math.hypot(x, y)), pan = Math.max(0, Math.min(127, Math.round(64 + 63 * x))), vel = Math.max(1, Math.min(127, Math.round(a.v * v * k.vel * (1 - .5 * d) * (y > 0 ? 1 - .2 * y : 1)))), note = Math.max(0, Math.min(127, k.note + n + a.p + pitch));
            tx(0xB0 | ch, 10, pan);
            tx(0x90 | ch, note, vel);
            voices++;
            a.lit = performance.now();
            setTimeout(function () { tx(0x80 | ch, note, 0); voices--; }, len);
        }, t);
    };
    try {
        for (var _b = __values(k.call()), _c = _b.next(); !_c.done; _c = _b.next()) {
            var _d = __read(_c.value, 4), t = _d[0], n = _d[1], v = _d[2], len = _d[3];
            _loop_1(t, n, v, len);
        }
    }
    catch (e_1_1) { e_1 = { error: e_1_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_1) throw e_1.error; }
    }
}
function flyPath(a) {
    var k = KIND[a.k], th = R() * Math.PI, ux = Math.cos(th), uy = Math.sin(th), pu = a.x * ux + a.y * uy, q = Math.sqrt(pu * pu - (a.x * a.x + a.y * a.y) + 2.56), t1 = -pu - q, t2 = -pu + q, dur = k.dur * 1000 * 100 / a.b;
    return [[0, a.x + t1 * ux, a.y + t1 * uy], [dur, a.x + t2 * ux, a.y + t2 * uy], [dur * 1.6 + 1500, a.x + t2 * ux, a.y + t2 * uy]];
}
function moverOff(a) {
    var e_2, _a;
    var ch = a.ch & 15;
    try {
        for (var _b = __values(a.held || []), _c = _b.next(); !_c.done; _c = _b.next()) {
            var n = _c.value;
            tx(0x80 | ch, n, 0);
        }
    }
    catch (e_2_1) { e_2 = { error: e_2_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_2) throw e_2.error; }
    }
    a.held = [];
    a.on = 0;
    tx(0xB0 | ch, 10, 64);
    tx(0xB0 | ch, 7, 127);
    tx(0xE0 | ch, 0, 64);
    a.sp = a.sv = a.sb = -99;
}
var nt = function (a, n) { return Math.max(0, Math.min(127, n + a.p + pitch)); };
function moverTick(a, now) {
    var e_3, _a;
    var k = KIND[a.k], ch = a.ch & 15, _b = __read(at(a, now), 2), x = _b[0], y = _b[1], d = Math.hypot(x, y);
    if (!playing || d > 1.5) {
        if (a.on)
            moverOff(a);
        a.ld = undefined;
        return;
    }
    var dt = a.lt ? (now - a.lt) / 1000 : 0, v = dt > 0 && a.ld !== undefined ? (d - a.ld) / dt * SCALE : 0;
    a.ld = d;
    a.lt = now;
    a.dop = (a.dop || 0) * .6 + .4 * 12 * Math.log2(SOUND / (SOUND + Math.max(-300, Math.min(300, v))));
    if (k.revs) {
        if (!(now < a.nr)) {
            a.rt = (R() * 2.4 - 1.2);
            a.nr = now + 250 + R() * 700;
        }
        a.rv = (a.rv || 0) * .7 + .3 * a.rt;
    }
    var extra = (k.revs ? a.rv : 0) + (a.k == 'whale' ? .25 * Math.sin(now / 900) : 0);
    var pan = Math.max(0, Math.min(127, Math.round(64 + 63 * (d > 1 ? x / d : x)))), vol = Math.max(0, Math.round(d <= 1 ? 127 * (1 - .55 * d) * (y > 0 ? 1 - .15 * y : 1) : 127 * .45 * Math.max(0, 1 - (d - 1) / .5))), bend = Math.max(0, Math.min(16383, 8192 + Math.round((a.dop + extra) / 2 * 8191)));
    if (!a.on) {
        tx(0xB0 | ch, 10, pan);
        tx(0xB0 | ch, 7, vol);
        tx(0xE0 | ch, bend & 127, bend >> 7);
        a.sp = pan;
        a.sv = vol;
        a.sb = bend;
        a.held = k.notes.map(function (n) { return nt(a, n); });
        try {
            for (var _c = __values(a.held), _d = _c.next(); !_d.done; _d = _c.next()) {
                var n = _d.value;
                tx(0x90 | ch, n, Math.max(1, Math.min(127, Math.round(a.v * k.vel))));
            }
        }
        catch (e_3_1) { e_3 = { error: e_3_1 }; }
        finally {
            try {
                if (_d && !_d.done && (_a = _c.return)) _a.call(_c);
            }
            finally { if (e_3) throw e_3.error; }
        }
        a.on = 1;
        a.lit = now;
        if (k.horn) {
            var h_1 = k.horn.map(function (n) { return nt(a, n); });
            setTimeout(function () { if (!a.on)
                return; h_1.forEach(function (n) { return tx(0x90 | ch, n, 110); }); setTimeout(function () { return h_1.forEach(function (n) { return tx(0x80 | ch, n, 0); }); }, 900); }, 300 + R() * 800);
        }
        a.nr2 = now + 800 + R() * 1500;
        return;
    }
    if (Math.abs(pan - a.sp) >= 1) {
        tx(0xB0 | ch, 10, pan);
        a.sp = pan;
    }
    if (Math.abs(vol - a.sv) >= 2) {
        tx(0xB0 | ch, 7, vol);
        a.sv = vol;
    }
    if (Math.abs(bend - a.sb) >= 40) {
        tx(0xE0 | ch, bend & 127, bend >> 7);
        a.sb = bend;
    }
    if (now >= a.nr2) {
        a.nr2 = now + 1500 + R() * 2500;
        a.lit = now;
        if (k.roar) {
            var n_1 = nt(a, k.roar[R() * k.roar.length | 0]);
            tx(0x90 | ch, n_1, 127);
            setTimeout(function () { return tx(0x80 | ch, n_1, 0); }, 700);
        }
        if (k.song) {
            var o = a.held[0], n = nt(a, k.song[R() * k.song.length | 0]);
            tx(0x80 | ch, o, 0);
            tx(0x90 | ch, n, Math.round(a.v * k.vel));
            a.held = [n];
        }
    }
}
var mt = 0;
function tick() {
    var e_4, _a, e_5, _b, _c, _d;
    var now = performance.now();
    if (now - mt >= 50) {
        mt = now;
        try {
            for (var A_1 = __values(A), A_1_1 = A_1.next(); !A_1_1.done; A_1_1 = A_1.next()) {
                var a = A_1_1.value;
                if (KIND[a.k].m)
                    moverTick(a, now);
            }
        }
        catch (e_4_1) { e_4 = { error: e_4_1 }; }
        finally {
            try {
                if (A_1_1 && !A_1_1.done && (_a = A_1.return)) _a.call(A_1);
            }
            finally { if (e_4) throw e_4.error; }
        }
    }
    if (playing)
        try {
            for (var A_2 = __values(A), A_2_1 = A_2.next(); !A_2_1.done; A_2_1 = A_2.next()) {
                var a = A_2_1.value;
                if (KIND[a.k].m) {
                    if (a.w && !a.path && (drag === null || drag === void 0 ? void 0 : drag.a) !== a) {
                        a.dx = (a.dx || 0) * .98 + (R() - .5) * .0016;
                        a.dy = (a.dy || 0) * .98 + (R() - .5) * .0016;
                        _c = __read(clamp(a.x + a.dx, a.y + a.dy), 2), a.x = _c[0], a.y = _c[1];
                    }
                    continue;
                }
                if (!a.next)
                    a.next = now + R() * KIND[a.k].every;
                if (now >= a.next) {
                    play(a);
                    a.next = now + KIND[a.k].every * (.6 + R() * .8) * 100 / a.b;
                }
                if (a.w && !a.path && (drag === null || drag === void 0 ? void 0 : drag.a) !== a) {
                    a.dx = (a.dx || 0) * .98 + (R() - .5) * .0016;
                    a.dy = (a.dy || 0) * .98 + (R() - .5) * .0016;
                    _d = __read(clamp(a.x + a.dx, a.y + a.dy), 2), a.x = _d[0], a.y = _d[1];
                }
            }
        }
        catch (e_5_1) { e_5 = { error: e_5_1 }; }
        finally {
            try {
                if (A_2_1 && !A_2_1.done && (_b = A_2.return)) _b.call(A_2);
            }
            finally { if (e_5) throw e_5.error; }
        }
    draw(now);
    requestAnimationFrame(tick);
}
function me() {
    var e_6, _a;
    g.save();
    g.translate(C, C);
    g.scale(1.4, 1.4);
    g.lineWidth = 2.5;
    g.strokeStyle = '#cfeee0';
    g.fillStyle = '#1d3b31';
    g.beginPath();
    g.ellipse(0, 14, 46, 17, 0, 0, 7);
    g.fill();
    g.stroke();
    try {
        for (var _b = __values([-1, 1]), _c = _b.next(); !_c.done; _c = _b.next()) {
            var s = _c.value;
            g.fillStyle = s < 0 ? '#5aa9e6' : '#e6735a';
            g.beginPath();
            g.ellipse(s * 22, 0, 5, 9, 0, 0, 7);
            g.fill();
            g.stroke();
        }
    }
    catch (e_6_1) { e_6 = { error: e_6_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_6) throw e_6.error; }
    }
    g.fillStyle = '#2a4a3f';
    g.beginPath();
    g.ellipse(0, 0, 19, 22, 0, 0, 7);
    g.fill();
    g.stroke();
    g.beginPath();
    g.moveTo(-6, -20);
    g.lineTo(0, -30);
    g.lineTo(6, -20);
    g.stroke();
    g.font = '700 13px sans-serif';
    g.fillStyle = '#5aa9e6';
    g.fillText('L', -38, -6);
    g.fillStyle = '#e6735a';
    g.fillText('R', 38, -6);
    g.restore();
}
function draw(now) {
    var e_7, _a;
    g.clearRect(0, 0, W, W);
    g.strokeStyle = 'rgba(255,255,255,0.078)';
    g.lineWidth = 2;
    try {
        for (var _b = __values([1 / 3, 2 / 3, 1]), _c = _b.next(); !_c.done; _c = _b.next()) {
            var r = _c.value;
            g.beginPath();
            g.arc(C, C, RAD * r, 0, 7);
            g.stroke();
        }
    }
    catch (e_7_1) { e_7 = { error: e_7_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_7) throw e_7.error; }
    }
    g.fillStyle = 'rgba(255,255,255,0.188)';
    g.font = '600 18px sans-serif';
    g.textAlign = 'center';
    g.fillText('FRONT', C, 40);
    g.fillText('L', 22, C + 6);
    g.fillText('R', W - 22, C + 6);
    g.fillText('BEHIND', C, W - 26);
    me();
    A.forEach(function (a, i) {
        var _a = __read(at(a, now), 2), x = _a[0], y = _a[1], px = C + x * RAD, py = C + y * RAD;
        if (a.path) {
            g.strokeStyle = 'rgba(143,211,182,0.251)';
            g.lineWidth = 3;
            g.beginPath();
            a.path.forEach(function (_a, j) {
                var _b = __read(_a, 3), u = _b[1], v = _b[2];
                return j ? g.lineTo(C + u * RAD, C + v * RAD) : g.moveTo(C + u * RAD, C + v * RAD);
            });
            g.stroke();
        }
        var glow = Math.max(0, 1 - (now - (a.lit || 0)) / 250);
        if (glow) {
            g.fillStyle = "rgba(143,211,182,".concat(glow * .5, ")");
            g.beginPath();
            g.arc(px, py, 34 + glow * 10, 0, 7);
            g.fill();
        }
        if (i == sel) {
            g.strokeStyle = '#fff';
            g.lineWidth = 3;
            g.beginPath();
            g.arc(px, py, 30, 0, 7);
            g.stroke();
        }
        g.font = '40px sans-serif';
        g.fillText(KIND[a.k].e, px, py + 14);
    });
    if (drag === null || drag === void 0 ? void 0 : drag.rec) {
        g.fillStyle = '#d94b3d';
        g.beginPath();
        g.arc(W - 30, 30, 12, 0, 7);
        g.fill();
    }
}
cv.onpointerdown = function (e) {
    var _a = __read(xy(e), 2), x = _a[0], y = _a[1], now = performance.now();
    var hit = -1, best = .12;
    A.forEach(function (a, i) { var _a = __read(at(a, now), 2), u = _a[0], v = _a[1], d = Math.hypot(u - x, v - y); if (d < best) {
        best = d;
        hit = i;
    } });
    if (hit < 0) {
        if (!pick)
            return say('Pick an animal above first.');
        if (A.length >= 16)
            return say('16 animals is the most.', 1);
        var _b = __read(clamp(x, y), 2), cx = _b[0], cy = _b[1];
        var mv = !!KIND[pick].m, o = { k: pick, ch: mv ? freeCh() : +(keep('sch') || 0), x: cx, y: cy, p: 0, v: 127, b: 100, w: pick == 'whale' ? 1 : 0, path: null, t0: performance.now(), prog: mv ? freeProg(KIND[pick].hint) : undefined };
        if (mv && o.ch < 0)
            return say('No free MIDI channel left.', 1);
        if (mv && KIND[pick].dur)
            o.path = flyPath(o);
        A.push(o);
        sel = A.length - 1;
        save();
        editor();
        if (mv)
            say(KIND[pick].dur ? 'It flies through where you tapped, again and again. SET UP SOUNDS once, then PLAY.' : 'It stays near where you tapped. SET UP SOUNDS once, then PLAY.');
        return;
    }
    sel = hit;
    editor();
    cv.setPointerCapture(e.pointerId);
    var a = A[hit];
    var rec = on;
    if (!rec)
        a.path = null;
    drag = { a: a, id: e.pointerId, rec: rec, t0: now, pts: [__spreadArray([0], __read(at(a, now)), false)] };
};
cv.onpointermove = function (e) { if (!drag || e.pointerId !== drag.id)
    return; var _a = __read(clamp.apply(void 0, __spreadArray([], __read(xy(e)), false)), 2), x = _a[0], y = _a[1]; drag.a.x = x; drag.a.y = y; if (drag.rec)
    drag.pts.push([performance.now() - drag.t0, x, y]); };
cv.onpointerup = cv.onpointercancel = function (e) {
    if (!drag || e.pointerId !== drag.id)
        return;
    var d = drag;
    drag = null;
    if (d.rec && d.pts.length > 4 && d.pts[d.pts.length - 1][0] > 400) {
        d.pts.push(__spreadArray([d.pts[d.pts.length - 1][0] + 300], __read(d.pts[0].slice(1)), false));
        d.a.path = d.pts;
        d.a.t0 = performance.now();
        say('Path kept: it walks that way again and again. REC again for another animal.');
    }
    save();
    editor();
};
for (var c = 0; c < 16; c++)
    $('ech').add(new Option('MIDI ' + (c + 1), c));
function freeCh() { var u = new Set(A.map(function (a) { return a.ch & 15; })); u.add(+(keep('sch') || 0)); for (var c = 1; c < 16; c++)
    if (!u.has(c))
        return c; return -1; }
function freeProg(h) { if (!progs)
    return undefined; var u = new Set(A.map(function (a) { return a.prog; })); u.add(+$('apg').value); var i = progs.findIndex(function (p) { return p.name == h; }); if (i >= 0 && !u.has(i))
    return i; i = progs.findIndex(function (p, j) { return !u.has(j); }); return i < 0 ? undefined : i; }
function editor() {
    var _a;
    var a = A[sel];
    $('ed').hidden = !a;
    if (!a)
        return;
    var mv = !!KIND[a.k].m;
    $('mrow').hidden = !mv;
    $('ef').hidden = !mv || !KIND[a.k].dur;
    $('ebl').textContent = mv ? 'Speed' : 'Busy';
    $('ef').classList.toggle('l', !!(mv && a.path));
    if (mv && progs) {
        if (a.prog === undefined)
            a.prog = freeProg(KIND[a.k].hint);
        $('mpg').value = (_a = a.prog) !== null && _a !== void 0 ? _a : '';
    }
    $('en').textContent = KIND[a.k].e + ' ' + a.k.toUpperCase() + (a.path ? ' (walks its path)' : '');
    $('ech').value = a.ch;
    [['ep', 'p'], ['ev', 'v'], ['eb', 'b']].forEach(function (_a) {
        var _b = __read(_a, 2), id = _b[0], f = _b[1];
        $(id).value = a[f];
        $(id + 'o').value = a[f];
    });
    $('ew').classList.toggle('l', !!a.w);
    $('ew').setAttribute('aria-pressed', !!a.w);
    $('ec').disabled = !a.path;
}
[['ep', 'p'], ['ev', 'v'], ['eb', 'b']].forEach(function (_a) {
    var _b = __read(_a, 2), id = _b[0], f = _b[1];
    return $(id).oninput = function () { var a = A[sel]; if (!a)
        return; a[f] = +$(id).value; $(id + 'o').value = a[f]; if (f == 'b' && KIND[a.k].m && KIND[a.k].dur && a.path) {
        a.path = flyPath(a);
        a.t0 = performance.now();
    } if (f == 'p' && a.on)
        moverOff(a); save(); };
});
$('ef').onclick = function () { var a = A[sel]; if (!a)
    return; if (a.path)
    a.path = null;
else {
    a.path = flyPath(a);
    a.t0 = performance.now();
} save(); editor(); };
$('mpg').onchange = function () { var a = A[sel]; if (!a)
    return; a.prog = +$('mpg').value; save(); say('SET UP SOUNDS to hear the new sound.'); };
$('ech').onchange = function () { var a = A[sel]; if (!a)
    return; if (a.on)
    moverOff(a); a.ch = +$('ech').value; if (!KIND[a.k].m)
    keep('sch', a.ch); save(); };
$('ew').onclick = function () { var a = A[sel]; if (!a)
    return; a.w = a.w ? 0 : 1; save(); editor(); };
$('ec').onclick = function () { var a = A[sel]; if (!a)
    return; a.path = null; save(); editor(); };
$('ex').onclick = function () { if (sel < 0)
    return; if (A[sel].on)
    moverOff(A[sel]); A.splice(sel, 1); sel = -1; save(); editor(); };
all('.zoo button').forEach(function (b) { return b.onclick = function () { pick = b.dataset.a; all('.zoo button').forEach(function (x) { return x.classList.toggle('l', x == b); }); say('Tap the circle to put a ' + pick + ' there. Up is in front of you.'); }; });
var PL = [['FIELD', 'OFF', 0, 0, 0, 0, 0, 0], ['SMALL ROOM', 'ROOM', 55, 22, 0, 0, 10, 0], ['BIG ROOM', 'ROOM', 70, 75, 0, 0, 10, 0], ['HALL', 'HALL', 75, 85, 0, 0, 15, 0], ['CAVE', 'HALL', 110, 127, 0, 0, 40, 0],
    ['FOREST', 'ROOM', 40, 45, 0, 0, 50, 0], ['CITY', 'SLAPBACK', 55, 45, 35, 0, 10, 0], ['MOUNTAINS', 'ECHO', 65, 127, 22, 0, 25, 0], ['VALLEY', 'PINGPONG', 60, 95, 70, 0, 30, 0], ['UNDERWATER', 'CHORUS', 95, 100, 0, 18, 85, -3]];
var place = +(keep('place') || 0), size = +(keep('size') || 50), damp = keep('damp') === undefined ? 0 : +keep('damp'), fxl = null, pitch = 0;
PL.forEach(function (q, i) { var _a, _b; var b = document.createElement('button'); b.textContent = q[0]; b.dataset.p = i; b.onclick = function () { return goPlace(i, 1); }; (_b = (_a = $('pl')).appendChild) === null || _b === void 0 ? void 0 : _b.call(_a, b); });
function names() {
    return __awaiter(this, void 0, void 0, function () {
        var r, t, b, l, i;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    if (fxl)
                        return [2, fxl];
                    return [4, fetch('/fx?n=all')];
                case 1:
                    r = _a.sent();
                    return [4, r.text()];
                case 2:
                    t = _a.sent();
                    if (!r.ok)
                        throw Error(t);
                    b = (t.match(/../g) || []).map(function (v) { return parseInt(v, 16); }), l = [];
                    for (i = 0; i < b.length; i += 36)
                        l.push(String.fromCharCode.apply(String, __spreadArray([], __read(b.slice(i + 23, i + 31)), false)).replace(/\0/g, '').trim().toUpperCase());
                    if (b[0] != 70 || l.length != b[2])
                        throw Error('The S2000 is busy');
                    return [2, fxl = l];
            }
        });
    });
}
var tcc = function () { return Math.max(0, Math.min(127, Math.round(PL[place][3] * (.35 + 1.3 * size / 100)))); };
function dampNow() {
    var e_8, _a;
    var v = Math.round(64 - damp * .5);
    try {
        for (var _b = __values(new Set(A.map(function (a) { return a.ch & 15; }))), _c = _b.next(); !_c.done; _c = _b.next()) {
            var c = _c.value;
            tx(0xB0 | c, 74, v);
        }
    }
    catch (e_8_1) { e_8 = { error: e_8_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_8) throw e_8.error; }
    }
}
function goPlace(i, fresh) {
    return __awaiter(this, void 0, void 0, function () {
        var q, l, k, e_9;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    place = i;
                    keep('place', i);
                    q = PL[i];
                    pitch = q[7];
                    if (fresh) {
                        damp = q[6];
                        keep('damp', damp);
                    }
                    showPlace();
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 3, , 4]);
                    return [4, names()];
                case 2:
                    l = _a.sent(), k = q[1] == 'OFF' ? 0 : l.indexOf(q[1]);
                    if (k < 0)
                        return [2, say('This S2000 has no ' + q[1] + ' effect.', 1)];
                    tx(0xB0, 102, Math.ceil(k * 128 / l.length));
                    if (k)
                        setTimeout(function () { tx(0xB0, 103, q[2]); tx(0xB0, 104, tcc()); if (q[4])
                            tx(0xB0, 105, q[4]); if (q[5])
                            tx(0xB0, 106, q[5]); }, 700);
                    if (playing)
                        dampNow();
                    say(q[0] + (k ? ': ' + q[1] + ' on the S2000.' : ': no effect.'));
                    return [3, 4];
                case 3:
                    e_9 = _a.sent();
                    say('Could not ask the S2000 for its effects: ' + e_9.message, 1);
                    return [3, 4];
                case 4: return [2];
            }
        });
    });
}
function showPlace() { all('[data-p]').forEach(function (b) { return b.classList.toggle('l', +b.dataset.p == place); }); $('rs').value = size; $('rso').value = size; $('rd').value = damp; $('rdo').value = damp; }
$('rs').oninput = function () { size = +$('rs').value; $('rso').value = size; keep('size', size); clearTimeout(rsT); rsT = setTimeout(function () { if (place)
    tx(0xB0, 104, tcc()); }, 60); };
var rsT = 0;
$('rd').oninput = function () { damp = +$('rd').value; $('rdo').value = damp; keep('damp', damp); if (playing)
    dampNow(); };
showPlace();
pitch = PL[place][7];
function quiet() {
    var e_10, _a, e_11, _b;
    try {
        for (var A_3 = __values(A), A_3_1 = A_3.next(); !A_3_1.done; A_3_1 = A_3.next()) {
            var a = A_3_1.value;
            if (a.on)
                moverOff(a);
        }
    }
    catch (e_10_1) { e_10 = { error: e_10_1 }; }
    finally {
        try {
            if (A_3_1 && !A_3_1.done && (_a = A_3.return)) _a.call(A_3);
        }
        finally { if (e_10) throw e_10.error; }
    }
    var chs = new Set(A.map(function (a) { return a.ch & 15; }));
    try {
        for (var chs_1 = __values(chs), chs_1_1 = chs_1.next(); !chs_1_1.done; chs_1_1 = chs_1.next()) {
            var c = chs_1_1.value;
            tx(0xB0 | c, 123, 0);
            tx(0xB0 | c, 10, 64);
            tx(0xB0 | c, 121, 0);
            tx(0xB0 | c, 7, 127);
            tx(0xE0 | c, 0, 64);
        }
    }
    catch (e_11_1) { e_11 = { error: e_11_1 }; }
    finally {
        try {
            if (chs_1_1 && !chs_1_1.done && (_b = chs_1.return)) _b.call(chs_1);
        }
        finally { if (e_11) throw e_11.error; }
    }
    voices = 0;
}
$('go').onclick = function () { playing = !playing; if (playing && A.some(function (a) { return KIND[a.k].m; }) && !keep('orig'))
    say('Moving things need SET UP SOUNDS first.', 1); $('go').textContent = playing ? 'STOP' : 'PLAY'; $('go').classList.toggle('l', !!playing); if (!playing)
    quiet();
else {
    A.forEach(function (a) { return a.next = 0; });
    dampNow();
    say(up ? 'Playing.' : 'Not connected to the panel yet.', !up);
} };
$('rec').onclick = function () { on = !on; $('rec').classList.toggle('l', !!on); $('rec').setAttribute('aria-pressed', !!on); say(on ? 'REC: drag an animal the way it should walk, then let go.' : 'REC off: dragging moves an animal and stops its path.'); };
$('hush').onclick = function () { if (playing)
    $('go').onclick(); quiet(); say('All quiet.'); };
var scene = +(keep('scene') || 0);
var sc = function () { return all('[data-s]').forEach(function (b) { return b.classList.toggle('l', +b.dataset.s == scene); }); };
sc();
all('[data-s]').forEach(function (b) { return b.onclick = function () {
    var s = keep('scene' + b.dataset.s);
    scene = +b.dataset.s;
    keep('scene', scene);
    sc();
    if (!s)
        return say('Scene ' + (scene + 1) + ' is empty: build one, then SAVE TO SCENE.');
    quiet();
    var o = JSON.parse(s);
    A = Array.isArray(o) ? o : o.A;
    A.forEach(function (a) { a.next = 0; a.t0 = performance.now(); });
    if (!Array.isArray(o)) {
        size = o.size;
        damp = o.damp;
        keep('size', size);
        goPlace(o.place, 0);
        if (playing)
            dampNow();
    }
    sel = -1;
    editor();
    save();
    say('Scene ' + (scene + 1) + '.');
}; });
$('sv').onclick = function () { keep('scene' + scene, JSON.stringify({ A: A.map(function (a) { return (__assign(__assign({}, a), { next: 0 })); }), place: place, size: size, damp: damp })); say('Saved to scene ' + (scene + 1) + '.'); };
var AK = '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.', two = function (v) { return [v & 127, v >> 7]; }, nibs = function (b) { return b.flatMap(function (v) { return [v & 15, v >> 4]; }); };
var toHex = function (b) { return b.map(function (x) { return x.toString(16).padStart(2, 0); }).join(''); }, fromHex = function (s) { return (s.match(/../g) || []).map(function (x) { return parseInt(x, 16); }); };
var msg = function (ch, op) {
    var a = [];
    for (var _i = 2; _i < arguments.length; _i++) {
        a[_i - 2] = arguments[_i];
    }
    return __spreadArray(__spreadArray([0xF0, 0x47, ch, op, 0x48], __read(a), false), [0xF7], false);
}, split = function (b) {
    var e_12, _a;
    var r = [];
    var m = null;
    try {
        for (var b_1 = __values(b), b_1_1 = b_1.next(); !b_1_1.done; b_1_1 = b_1.next()) {
            var x = b_1_1.value;
            if (x == 0xF0)
                m = [];
            if (m)
                m.push(x);
            if (x == 0xF7 && m) {
                r.push(m);
                m = null;
            }
        }
    }
    catch (e_12_1) { e_12 = { error: e_12_1 }; }
    finally {
        try {
            if (b_1_1 && !b_1_1.done && (_a = b_1.return)) _a.call(b_1);
        }
        finally { if (e_12) throw e_12.error; }
    }
    return r;
};
var part = function (ch, op, item, kg, at, n) { return msg.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([ch, op], __read(two(item)), false), [kg], false), __read(two(at)), false), __read(two(n)), false)); }, put = function (ch, op, item, kg, at, b) { return msg.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray(__spreadArray([ch, op], __read(two(item)), false), [kg], false), __read(two(at)), false), __read(two(b.length)), false), __read(nibs(b)), false)); };
var piece = function (m, n) { var d = m.slice(12, -1); if (d.length != 2 * n)
    throw Error('The answer was cut short'); return Array.from({ length: n }, function (_, i) { return d[2 * i] | d[2 * i + 1] << 4; }); };
var pnames = function (m) { return Array.from({ length: m[5] | m[6] << 7 }, function (_, k) { return m.slice(7 + 12 * k, 19 + 12 * k).map(function (c) { return AK[c] || ' '; }).join('').trim(); }); };
var line = Promise.resolve();
var ask = function (ms) { return line = line.catch(function () { return 0; }).then(function () { return __awaiter(void 0, void 0, void 0, function () {
    var r, _loop_2, i, r_1, r_1_1, m;
    var e_13, _a;
    return __generator(this, function (_b) {
        switch (_b.label) {
            case 0:
                r = [];
                _loop_2 = function (i) {
                    var p, c, t, a, x, e_14, s;
                    return __generator(this, function (_c) {
                        switch (_c.label) {
                            case 0:
                                p = ms.slice(i, i + 24);
                                c = new AbortController(), t = setTimeout(function () { return c.abort(); }, 15000);
                                a = void 0, x = void 0;
                                _c.label = 1;
                            case 1:
                                _c.trys.push([1, 4, 5, 6]);
                                return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: toHex(p.flat()), signal: c.signal })];
                            case 2:
                                a = _c.sent();
                                return [4, a.text()];
                            case 3:
                                x = _c.sent();
                                return [3, 6];
                            case 4:
                                e_14 = _c.sent();
                                throw Error('The panel is gone');
                            case 5:
                                clearTimeout(t);
                                return [7];
                            case 6:
                                if (!a.ok)
                                    throw Error(x);
                                s = split(fromHex(x));
                                if (s.length != p.length)
                                    throw Error('An answer is missing');
                                r.push.apply(r, __spreadArray([], __read(s), false));
                                return [2];
                        }
                    });
                };
                i = 0;
                _b.label = 1;
            case 1:
                if (!(i < ms.length)) return [3, 4];
                return [5, _loop_2(i)];
            case 2:
                _b.sent();
                _b.label = 3;
            case 3:
                i += 24;
                return [3, 1];
            case 4:
                try {
                    for (r_1 = __values(r), r_1_1 = r_1.next(); !r_1_1.done; r_1_1 = r_1.next()) {
                        m = r_1_1.value;
                        if (m[3] == 0x16 && m[5])
                            throw Error('The S2000 said no. Reload the page.');
                    }
                }
                catch (e_13_1) { e_13 = { error: e_13_1 }; }
                finally {
                    try {
                        if (r_1_1 && !r_1_1.done && (_a = r_1.return)) _a.call(r_1);
                    }
                    finally { if (e_13) throw e_13.error; }
                }
                return [2, r];
        }
    });
}); }); };
var nib = function (v, n) { return Array.from({ length: n }, function (_, k) { return v >> 4 * (n - 1 - k) & 15; }); }, peekMsg = function (seg, at, n) { return __spreadArray(__spreadArray(__spreadArray(__spreadArray([0xF0, 0x7D, 0x53, 4], __read(nib(seg, 4)), false), __read(nib(at, 4)), false), __read(nib(n, 2)), false), [0xF7], false); };
function selected() {
    return __awaiter(this, void 0, void 0, function () { var _a, m, d; return __generator(this, function (_b) {
        switch (_b.label) {
            case 0: return [4, ask([peekMsg(0, 0x758A, 1)])];
            case 1:
                _a = __read.apply(void 0, [_b.sent(), 1]), m = _a[0];
                if (m[1] != 0x7D || m[3] != 0x44)
                    throw Error('A wrong answer');
                d = m.slice(4, -1);
                return [2, d[8] << 4 | d[9]];
        }
    }); });
}
var SN = 99;
var progs = null;
function loadProgs() {
    return __awaiter(this, void 0, void 0, function () {
        var _a, m, nm, r_2, opts, k, d, e_15;
        var _b, _c;
        return __generator(this, function (_d) {
            switch (_d.label) {
                case 0:
                    _d.trys.push([0, 3, , 4]);
                    return [4, ask([msg(0, 2)])];
                case 1:
                    _a = __read.apply(void 0, [_d.sent(), 1]), m = _a[0], nm = pnames(m);
                    return [4, ask(nm.map(function (_, i) { return part(0, 0x27, i, 0, 0x0F, 2); }))];
                case 2:
                    r_2 = _d.sent();
                    progs = nm.map(function (n, i) { var p = piece(r_2[i], 2); return { name: n, no: p[0], ch: p[1] }; });
                    opts = function () { return progs.map(function (p, i) { return new Option(p.name, i); }); };
                    (_b = $('apg')).replaceChildren.apply(_b, __spreadArray([], __read(opts()), false));
                    (_c = $('mpg')).replaceChildren.apply(_c, __spreadArray([], __read(opts()), false));
                    k = keep('apg'), d = progs.findIndex(function (p) { return p.name == 'RS SINE'; });
                    $('apg').value = k !== undefined && progs[+k] ? k : Math.max(0, d);
                    editor();
                    return [3, 4];
                case 3:
                    e_15 = _d.sent();
                    $('apg').replaceChildren(new Option('No answer: ' + e_15.message));
                    setTimeout(loadProgs, 4000);
                    return [3, 4];
                case 4: return [2];
            }
        });
    });
}
$('apg').onchange = function () { return keep('apg', $('apg').value); };
$('setup').onclick = function () { return __awaiter(void 0, void 0, void 0, function () {
    var ach, plan, A_4, A_4_1, a, seen, plan_1, plan_1_1, _a, i, orig, n, e_16, plan_2, plan_2_1, _b, i, i, plan_3, plan_3_1, _c, i, c, i, e_17;
    var e_18, _d, e_19, _e, e_20, _f, e_21, _g;
    return __generator(this, function (_h) {
        switch (_h.label) {
            case 0:
                if (!progs)
                    return [2, say('Still asking the S2000 for its programs.', 1)];
                ach = +(keep('sch') || 0), plan = [[+$('apg').value, ach]];
                try {
                    for (A_4 = __values(A), A_4_1 = A_4.next(); !A_4_1.done; A_4_1 = A_4.next()) {
                        a = A_4_1.value;
                        if (KIND[a.k].m) {
                            if (a.prog === undefined)
                                return [2, say('Pick a sound for the ' + a.k + '.', 1)];
                            plan.push([a.prog, a.ch & 15]);
                        }
                    }
                }
                catch (e_18_1) { e_18 = { error: e_18_1 }; }
                finally {
                    try {
                        if (A_4_1 && !A_4_1.done && (_d = A_4.return)) _d.call(A_4);
                    }
                    finally { if (e_18) throw e_18.error; }
                }
                seen = new Set();
                try {
                    for (plan_1 = __values(plan), plan_1_1 = plan_1.next(); !plan_1_1.done; plan_1_1 = plan_1.next()) {
                        _a = __read(plan_1_1.value, 1), i = _a[0];
                        if (seen.has(i))
                            return [2, say(progs[i].name + ' is used twice: each moving thing needs its own sound.', 1)];
                        seen.add(i);
                    }
                }
                catch (e_19_1) { e_19 = { error: e_19_1 }; }
                finally {
                    try {
                        if (plan_1_1 && !plan_1_1.done && (_e = plan_1.return)) _e.call(plan_1);
                    }
                    finally { if (e_19) throw e_19.error; }
                }
                orig = JSON.parse(keep('orig') || '{}');
                if (!(keep('orignum') === undefined)) return [3, 4];
                _h.label = 1;
            case 1:
                _h.trys.push([1, 3, , 4]);
                return [4, selected()];
            case 2:
                n = _h.sent();
                keep('orignum', n == SN ? progs[plan[0][0]].no : n);
                return [3, 4];
            case 3:
                e_16 = _h.sent();
                keep('orignum', progs[plan[0][0]].no);
                return [3, 4];
            case 4:
                try {
                    for (plan_2 = __values(plan), plan_2_1 = plan_2.next(); !plan_2_1.done; plan_2_1 = plan_2.next()) {
                        _b = __read(plan_2_1.value, 1), i = _b[0];
                        if (!(i in orig))
                            orig[i] = [progs[i].no, progs[i].ch];
                    }
                }
                catch (e_20_1) { e_20 = { error: e_20_1 }; }
                finally {
                    try {
                        if (plan_2_1 && !plan_2_1.done && (_f = plan_2.return)) _f.call(plan_2);
                    }
                    finally { if (e_20) throw e_20.error; }
                }
                for (i in orig)
                    if (!seen.has(+i)) {
                        plan.push([+i, orig[i][1]]);
                    }
                _h.label = 5;
            case 5:
                _h.trys.push([5, 7, , 8]);
                keep('orig', JSON.stringify(orig));
                return [4, ask(plan.map(function (_a) {
                        var _b = __read(_a, 2), i = _b[0], c = _b[1];
                        return put(0, 0x28, i, 0, 0x0F, seen.has(i) ? [SN, c] : orig[i]);
                    }))];
            case 6:
                _h.sent();
                try {
                    for (plan_3 = __values(plan), plan_3_1 = plan_3.next(); !plan_3_1.done; plan_3_1 = plan_3.next()) {
                        _c = __read(plan_3_1.value, 2), i = _c[0], c = _c[1];
                        progs[i].no = seen.has(i) ? SN : orig[i][0];
                        progs[i].ch = c;
                    }
                }
                catch (e_21_1) { e_21 = { error: e_21_1 }; }
                finally {
                    try {
                        if (plan_3_1 && !plan_3_1.done && (_g = plan_3.return)) _g.call(plan_3);
                    }
                    finally { if (e_21) throw e_21.error; }
                }
                for (i in orig)
                    if (!seen.has(+i))
                        delete orig[i];
                keep('orig', JSON.stringify(orig));
                tx(0xC0, SN, 0);
                say('Set up: ' + __spreadArray([], __read(seen), false).map(function (i) { return progs[i].name; }).join(', ') + ' play together (program 100).');
                return [3, 8];
            case 7:
                e_17 = _h.sent();
                say('Could not set up: ' + e_17.message, 1);
                return [3, 8];
            case 8: return [2];
        }
    });
}); };
$('give').onclick = function () { return __awaiter(void 0, void 0, void 0, function () {
    var orig, ks, ks_1, ks_1_1, i, n, e_22;
    var e_23, _a;
    return __generator(this, function (_b) {
        switch (_b.label) {
            case 0:
                orig = JSON.parse(keep('orig') || '{}'), ks = Object.keys(orig);
                if ($('go').textContent == 'STOP')
                    $('go').onclick();
                quiet();
                if (!ks.length)
                    return [2, say('Nothing to give back.')];
                _b.label = 1;
            case 1:
                _b.trys.push([1, 3, , 4]);
                return [4, ask(ks.map(function (i) { return put(0, 0x28, +i, 0, 0x0F, orig[i]); }))];
            case 2:
                _b.sent();
                if (progs)
                    try {
                        for (ks_1 = __values(ks), ks_1_1 = ks_1.next(); !ks_1_1.done; ks_1_1 = ks_1.next()) {
                            i = ks_1_1.value;
                            progs[i].no = orig[i][0];
                            progs[i].ch = orig[i][1];
                        }
                    }
                    catch (e_23_1) { e_23 = { error: e_23_1 }; }
                    finally {
                        try {
                            if (ks_1_1 && !ks_1_1.done && (_a = ks_1.return)) _a.call(ks_1);
                        }
                        finally { if (e_23) throw e_23.error; }
                    }
                n = +keep('orignum');
                tx(0xC0, isNaN(n) ? 0 : n, 0);
                keep('orig', '');
                try {
                    localStorage.removeItem('orig');
                    localStorage.removeItem('orignum');
                }
                catch (e) { }
                say('Your sounds are back as they were.');
                return [3, 4];
            case 3:
                e_22 = _b.sent();
                say('Could not give them back: ' + e_22.message, 1);
                return [3, 4];
            case 4: return [2];
        }
    });
}); };
loadProgs();
$('help').onclick = function () { return say('Tap a kind, tap the circle. Drag to move. REC + drag = it walks that path. Moving things: SET UP SOUNDS once. PLAY starts them all.'); };
editor();
requestAnimationFrame(tick);
</script><script src=/rs.js></script></html>)WSPAC";
static const char WEB_SOUNDS[] PROGMEM = R"WSOUN(<!doctype html><html lang=en><meta charset=utf-8><script>window.__CSSV=[["body",{"--print":"#121315"}]];window.__GF=[[".two","",[1,1],8]];(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#141516"><title>S2000 sounds</title>
<style>*{box-sizing:border-box}
body{margin:0 auto;padding:14px 14px 40px;background:#15131f;color:#eceaf6;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:560px}
h1{font-size:20px;margin:0;letter-spacing:-.4px}
header{display:flex;align-items:center;justify-content:space-between;margin-bottom:14px}
a{color:#b9a5ff;padding:10px 0}
button,input,label.b{font:inherit;color:inherit;border:0;border-radius:7px;background:#2c2841;padding:13px;min-height:48px}
button:disabled{opacity:.4}
label.b,.go{display:block;width:100%;text-align:center;background:#6b4be8;color:#fff;font-size:17px;padding:17px;cursor:pointer}
label.b input{position:absolute;opacity:0;width:1px;height:1px}
label.b:focus-within,button:focus-visible,input:focus-visible{outline:2px solid #fff;outline-offset:2px}
.two{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin:12px 0}
.two .l{background:#eceaf6;color:#15131f}
ul{list-style:none;padding:0;margin:10px 0}
li{display:grid;grid-template-columns:40px 1fr auto 48px;gap:8px;align-items:center;border-bottom:1px solid #2c2841;padding:5px 0}
li i{color:#9d97b8;font-style:normal;font-weight:500;font-size:13px}
li input{width:100%;background:rgba(0,0,0,0);padding:8px 4px;text-transform:uppercase}
li button{background:rgba(0,0,0,0);color:#ff9b8a}
#name{width:100%;text-transform:uppercase;margin:4px 0 12px}
small{color:#9d97b8;font-weight:500}
#bar{height:10px;border-radius:5px;background:#2c2841;overflow:hidden;margin:8px 0 4px}
#bar b{display:block;height:100%;width:0;background:#6b4be8}
.c{display:flex;gap:10px;align-items:center;margin:0 0 12px;min-height:44px}
.c input{width:24px;height:24px;min-height:0;accent-color:#6b4be8}
#s{min-height:44px;margin:12px 0;white-space:pre-line}
#s.bad{color:#ff9b8a}
#s.ok{color:#7dea9c}
h2{font-size:15px;margin:26px 0 0}
html{background:#c9cdd1}
body{--print:#121315;color:var(--print);font-weight:700;letter-spacing:.2px;min-height:100vh;max-width:none;background:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='600' height='200'%3E%3Cfilter id='n' x='0' y='0' width='1' height='1'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.006 .75' numOctaves='3' stitchTiles='stitch'/%3E%3CfeColorMatrix values='0 0 0 0 .1 0 0 0 0 .11 0 0 0 0 .13 0 0 0 1.1 -.4'/%3E%3C/filter%3E%3Crect width='600' height='200' filter='url(%23n)'/%3E%3C/svg%3E"),
 linear-gradient(103deg,#dfe2e5,#f6f7f8 14%,#ccd0d4 30%,#eceef0 46%,#bcc1c6 63%,#e8eaec 80%,#c6cacf);background-attachment:fixed}
body>*{max-width:600px;margin-left:auto;margin-right:auto}
header{max-width:none;margin:-14px -14px 14px;padding:7px 14px;padding:7px max(14px,calc(50% - 286px));background:#141516;color:#e4e6e8;box-shadow:0 1px 0 #fff}
h1{font:italic 700 19px Georgia,"Times New Roman",serif;letter-spacing:0}
header a{display:inline-flex;align-items:center;height:28px;padding:0 10px;color:#e4e6e8;background:#222427;border:1px solid #74777a;border-radius:2px;text-decoration:none;font-size:11px;letter-spacing:1px;text-transform:uppercase}
a{color:var(--print)}
h2{color:var(--print);font-size:12px;letter-spacing:2px;text-transform:uppercase;border-bottom:1.5px solid var(--print);padding-bottom:4px}
button,summary,label.b{color:var(--print);border-radius:3px;background:linear-gradient(#f4f5f6,#d3d6d9 30%,#aeb3b8);box-shadow:inset 0 1px 0 #fff,inset 1px 0 0 rgba(255,255,255,0.6),0 0 0 1px #2a2c2f,0 2px 3px rgba(0,0,0,0.467);letter-spacing:.5px}
button:active{background:#a3a8ad;box-shadow:inset 0 2px 3px rgba(0,0,0,0.4),0 0 0 1px #333}
button[aria-pressed=true],details[open] summary,.two .l{color:var(--print);background:linear-gradient(#fff,#f0939f);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 0 10px 1px rgba(255,45,70,0.6)}
.go,label.b{color:var(--print);background:linear-gradient(#fff,#a8e6b9);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 2px 3px rgba(0,0,0,0.467),0 0 10px 1px rgba(31,202,79,0.4)}
button small,.quick small{color:#3a3d41}
select,input[type=text],input:not([type]),#name,li input{color:#ffb547;background:#0b0906;border:0;border-radius:3px;box-shadow:inset 0 0 0 1px #000,inset 0 2px 6px #000,0 1px 0 rgba(255,255,255,0.6);font-family:Consolas,"Courier New",monospace;font-weight:400}
select{-webkit-appearance:none;-webkit-appearance:none;appearance:none;padding-right:28px;background:#0b0906 url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='10' height='6'%3E%3Cpath d='M0 0h10L5 6z' fill='%23ffb547'/%3E%3C/svg%3E") no-repeat right 10px center}
li input{background:#0b0906;color:#ffb547}
.f output{color:#ffb547;background:#0b0906;border-radius:3px;padding:6px 4px;box-shadow:inset 0 0 0 1px #000;font:400 14px Consolas,"Courier New",monospace}
.f.new output{color:#ff6a7c}
input[type=range]{-webkit-appearance:none;-webkit-appearance:none;appearance:none;background:none}
input[type=range]::-webkit-slider-runnable-track{height:6px;border-radius:3px;background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
input[type=range]::-moz-range-track{height:6px;border-radius:3px;background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:20px;height:32px;margin-top:-13px;border-radius:3px;border:0;background:linear-gradient(90deg,#9aa0a5,#f4f5f6 30%,#c8ccd0 46%,#0b0c0d 47%,#0b0c0d 53%,#c8ccd0 54%,#eef0f1 70%,#8d9398);box-shadow:0 0 0 1px #111,0 3px 4px rgba(0,0,0,0.533)}
input[type=range]::-moz-range-thumb{width:20px;height:32px;border-radius:3px;border:0;background:linear-gradient(90deg,#9aa0a5,#f4f5f6 30%,#c8ccd0 46%,#0b0c0d 47%,#0b0c0d 53%,#c8ccd0 54%,#eef0f1 70%,#8d9398);box-shadow:0 0 0 1px #111,0 3px 4px rgba(0,0,0,0.533)}
input[type=range]:disabled{opacity:.45}
input[type=checkbox]{accent-color:#121315}
#s,#xs,#gs,.hint,small,li i{color:#3a3d41}
#s.bad,#xs.bad,#w.x,li button{color:#b3001b}
#s.ok{color:#0a7d32}
li{border-bottom-color:rgba(0,0,0,0.2)}
#bar{background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
#bar b{background:linear-gradient(90deg,#1fca4f,#a8ffbf)}
#k{max-width:none;background:#141516;box-shadow:0 -1px 0 #fff}
#k button{color:#121315;background:linear-gradient(#fff,#e6e8ea 80%,#c9cdd1);box-shadow:inset 0 -3px 0 #b3b8bd,0 0 0 1px #000;border-radius:0 0 4px 4px}
#k button.d{color:#fff;background:linear-gradient(#ffb3bd,#ff2d46);box-shadow:0 0 0 1px #000,0 0 12px 2px rgba(255,45,70,0.6)}
#mx{background:#191a1b;padding:6px;border-radius:3px;box-shadow:inset 0 0 0 1px #000,0 1px 0 rgba(255,255,255,0.467)}
#mx span{color:#9fa3a8}
#mx .d{color:#e4e6e8}
#mx .c{background:#2a2c2f}
#mx .c.no{background:#1e1f21}
#mx .c i{background:#3ddc84;box-shadow:0 0 6px #3ddc84}
#mx .c i.n{background:#ffb300;box-shadow:0 0 6px #ffb300}
#mx .c i.z{background:none;border-color:#e4e6e8;box-shadow:none}
@supports not (--a:0){body{color:#121315}
a{color:#121315}
h2{color:#121315;border-bottom:1.5px solid #121315}
button,summary,label.b{color:#121315}
button[aria-pressed=true],details[open] summary,.two .l{color:#121315}
.go,label.b{color:#121315}}
@supports not (display:grid){.c>*+*{margin-left:10px}
.two{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.two>*:nth-child(2n+1){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.two>*:nth-child(2n+2){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.two>*:nth-child(n+3){margin-top:8px}
li{display:-webkit-flex;display:flex;-webkit-align-items:center;align-items:center}
li>*:nth-child(1){-webkit-flex:none;flex:none;min-width:0;width:40px;margin-right:8px}
li>*:nth-child(2){-webkit-flex:1 1 0px;flex:1 1 0px;min-width:0;margin-right:8px}
li>*:nth-child(3){-webkit-flex:none;flex:none;min-width:0;margin-right:8px}
li>*:nth-child(4){-webkit-flex:none;flex:none;min-width:0;width:48px}}</style>
<header><h1>Sounds to the S2000</h1><a href="/">Pads</a></header>
<label class=b>Pick sounds<input type=file id=f multiple accept="audio/*,.wav,.mp3,.m4a,.aac,.ogg,.flac,.aif,.aiff"></label>
<div class=two><button id=kit>One sound per pad</button><button id=keys>Across the keys</button></div>
<ul id=l></ul><label><small>Name on the S2000</small><input id=name maxlength=12 autocomplete=off spellcheck=false></label>
<label class=c><input type=checkbox id=clr>Empty the S2000's memory first</label><button class=go id=go disabled>Send and load</button><p id=s role=status></p>
<h2>On the drive</h2><div id=bar><b></b></div><small id=free></small><ul id=v></ul>
<script>var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var CL = 8192, NC = 512, FAT = 0x70A, VOL = 0xCA, hex = function (s) { return Uint8Array.from(s.match(/../g), function (x) { return parseInt(x, 16); }); }, PT = hex('01000000000000000000000000000000001f01187f00ff630050140000030000003200001e000002000000000000000000000000000000000100000000000a0a0a00000000003200000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000'), KT = hex('020000187f000063000000000063632d00000000006363630000000000000004ffff0a0a0a0a0a0a0a0a0a0a0a0a0000000000000000ffffffff0a0a0a0a0a0a0a0a0a0a0a0a0000000000000000ffffffff0a0a0a0a0a0a0a0a0a0a0a0a0000000000000000ffffffff0a0a0a0a0a0a0a0a0a0a0a0a0000000000000000ffffffff0000000001010000000000000000000000000000'), HT = hex('00020000050d0a1a0f27143419411e4e235b28682d753282378f3c9c41a946b64bc350d055dd5aea5ff7640469116e1e732b78387d458252875f8c6c917996869b93a0a0a5adaabaafc7b4d4b9e1beeec3fbc808cd15d222d72fdc3ce149e656eb63f070f57dfa8aff9704a509b20ebf13cc18d91de622f327002c0d311a36273b344041454e4a5b4f68547559825e8f639c68a96db672c377d07cdd81ea86f78b049011951e9a2b9f38a445a952ae5fb36cb879bd86c293c7a0ccadd1bad6c7dbd4e0e1e5eed5bb2f00');
var clean = function (s) { return s.toUpperCase().replace(/[^0-9A-Z#+\-. ]/g, ' ').replace(/ +/g, ' ').trim().slice(0, 12).trim() || 'SOUND'; };
var enc = function (s) { return Uint8Array.from(s.padEnd(12).slice(0, 12), function (c) { var i = '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.'.indexOf(c); return i < 0 ? 10 : i; }); };
var dec = function (b) { return __spreadArray([], __read(b), false).map(function (i) { return '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.'[i] || ' '; }).join('').trim(); };
function sampleFile(name, pcm, root, mode) {
    var n = pcm.length, o = new Uint8Array(192 + 2 * n), d = new DataView(o.buffer);
    o[0] = 3;
    o[1] = 1;
    o[2] = root;
    o.set(enc(name), 3);
    o[15] = 0x80;
    o[16] = 1;
    o[19] = mode;
    d.setUint32(22, 0x100, true);
    d.setUint32(26, n, true);
    d.setUint32(34, n, true);
    for (var i = 0; i < 8; i++) {
        d.setUint32(38 + 12 * i, n, true);
        d.setUint32(44 + 12 * i, Math.min(n, 4896), true);
        d.setUint16(48 + 12 * i, 9999, true);
    }
    o[0x88] = o[0x89] = 255;
    d.setUint16(0x8A, 44100, true);
    for (var i = 0; i < n; i++)
        d.setInt16(192 + 2 * i, pcm[i], true);
    return o;
}
function programFile(name, num, groups) {
    var o = new Uint8Array(150 * (1 + groups.length)), d = new DataView(o.buffer);
    o.set(PT);
    d.setUint16(1, 150, true);
    o.set(enc(name), 3);
    o[15] = num;
    o[0x2A] = groups.length;
    groups.forEach(function (g, i) { var k = 150 * (i + 1); o.set(KT, k); d.setUint16(k + 1, i + 1 < groups.length ? k + 150 : 0, true); o[k + 3] = g.lo; o[k + 4] = g.hi; o.set(enc(g.name), k + 34); o[k + 46] = 0; o[k + 47] = 127; });
    return o;
}
var blank = function () { var h = new Uint8Array(3 * CL), d = new DataView(h.buffer); h.set(HT); for (var i = 0; i < 3; i++)
    d.setUint16(FAT + 2 * i, 0x4000, true); return h; };
var good = function (h) { return h.length >= 3 * CL && HT.subarray(0, 0xCA).every(function (x, i) { return h[i] == x; }); };
function volumes(h) { var d = new DataView(h.buffer, h.byteOffset), r = []; for (var i = 0; i < 100; i++) {
    var a = VOL + 16 * i;
    if (d.getUint16(a + 12, true))
        r.push({ slot: i, name: dec(h.subarray(a, a + 12)), type: d.getUint16(a + 12, true), dir: d.getUint16(a + 14, true) });
} return r; }
var freeList = function (h) { var d = new DataView(h.buffer, h.byteOffset), r = []; for (var c = 3; c < NC; c++)
    if (!d.getUint16(FAT + 2 * c, true))
        r.push(c); return r; };
var need = function (files) { return 2 + files.reduce(function (s, f) { return s + Math.ceil(f.data.length / CL); }, 0); };
function addVolume(h, name, files) {
    var e_1, _a;
    var d = new DataView(h.buffer, h.byteOffset), fr = freeList(h), used = volumes(h).map(function (v) { return v.slot; });
    var slot = 0;
    while (used.includes(slot))
        slot++;
    if (slot > 99)
        throw Error('100 folders is the limit.');
    if (need(files) > fr.length)
        throw Error('The drive is full. Erase something below.');
    if (files.length > 340)
        throw Error('Too many sounds.');
    var set = function (c, v) { return d.setUint16(FAT + 2 * c, v, true); }, out = [], dir = new Uint8Array(2 * CL), dd = new DataView(dir.buffer), d0 = fr.shift(), d1 = fr.shift();
    set(d0, d1);
    set(d1, 0x8000);
    files.forEach(function (f, i) {
        var n = Math.ceil(f.data.length / CL), cs = fr.splice(0, n), e = 24 * i;
        dir.set(enc(f.name), e);
        dir.set([0, 0, 6, 10, f.type, f.data.length & 255, f.data.length >> 8 & 255, f.data.length >> 16], e + 12);
        dd.setUint16(e + 20, cs[0], true);
        dd.setUint16(e + 22, 0x1100, true);
        cs.forEach(function (c, k) { set(c, k + 1 < n ? cs[k + 1] : 0xC000); var b = new Uint8Array(CL); b.set(f.data.subarray(k * CL, (k + 1) * CL)); out.push({ c: c, b: b }); });
    });
    out.push({ c: d0, b: dir.subarray(0, CL) }, { c: d1, b: dir.subarray(CL) });
    out.sort(function (a, b) { return a.c - b.c; });
    var a = VOL + 16 * slot;
    h.set(enc(name), a);
    d.setUint16(a + 12, 3, true);
    d.setUint16(a + 14, d0, true);
    var runs = [];
    try {
        for (var out_1 = __values(out), out_1_1 = out_1.next(); !out_1_1.done; out_1_1 = out_1.next()) {
            var o = out_1_1.value;
            var l = runs[runs.length - 1];
            if (l && l.c + l.bs.length == o.c)
                l.bs.push(o.b);
            else
                runs.push({ c: o.c, bs: [o.b] });
        }
    }
    catch (e_1_1) { e_1 = { error: e_1_1 }; }
    finally {
        try {
            if (out_1_1 && !out_1_1.done && (_a = out_1.return)) _a.call(out_1);
        }
        finally { if (e_1) throw e_1.error; }
    }
    return { slot: slot, pieces: runs.map(function (r) { var x = new Uint8Array(r.bs.length * CL); r.bs.forEach(function (b, i) { return x.set(b, i * CL); }); return { at: r.c * CL, data: x }; }) };
}
function dropVolume(h, v, dir) {
    var d = new DataView(h.buffer, h.byteOffset), gone = function (c) { for (var i = 0; i < NC && c > 2 && c < NC; i++) {
        var n = d.getUint16(FAT + 2 * c, true);
        d.setUint16(FAT + 2 * c, 0, true);
        c = n;
    } };
    for (var e = 0; e + 24 <= dir.length; e += 24)
        if (dir[e + 16])
            gone(dir[e + 20] | dir[e + 21] << 8);
    gone(v.dir);
    h.fill(0, VOL + 16 * v.slot, VOL + 16 * v.slot + 16);
}
function makeFiles(prog, sounds, kit, num) {
    var e_2, _a;
    var seen = {}, F = [];
    try {
        for (var sounds_1 = __values(sounds), sounds_1_1 = sounds_1.next(); !sounds_1_1.done; sounds_1_1 = sounds_1.next()) {
            var s = sounds_1_1.value;
            var n = clean(s.name), k = 2;
            while (seen[n])
                n = clean(s.name).slice(0, 10) + ' ' + k++;
            seen[n] = 1;
            F.push({ n: n, pcm: s.pcm });
        }
    }
    catch (e_2_1) { e_2 = { error: e_2_1 }; }
    finally {
        try {
            if (sounds_1_1 && !sounds_1_1.done && (_a = sounds_1.return)) _a.call(sounds_1);
        }
        finally { if (e_2) throw e_2.error; }
    }
    var smp = F.map(function (f, i) { return ({ name: f.n, type: 0xF3, data: sampleFile(f.n, f.pcm, kit ? 36 + i : 60, kit ? 3 : 2) }); });
    if (kit)
        return __spreadArray([{ name: prog, type: 0x70, data: programFile(prog, num, F.map(function (f, i) { return ({ name: f.n, lo: 36 + i, hi: 36 + i }); })) }], __read(smp), false);
    return __spreadArray(__spreadArray([], __read(F.map(function (f, i) { var n = F.length > 1 ? f.n : prog; return { name: n, type: 0x70, data: programFile(n, num + i, [{ name: f.n, lo: 24, hi: 127 }]) }; })), false), __read(smp), false);
}
function tidy(chs) {
    var e_3, _a, e_4, _b;
    var n = chs[0].length, x = new Float32Array(n);
    try {
        for (var chs_1 = __values(chs), chs_1_1 = chs_1.next(); !chs_1_1.done; chs_1_1 = chs_1.next()) {
            var c = chs_1_1.value;
            for (var i = 0; i < n; i++)
                x[i] += c[i] / chs.length;
        }
    }
    catch (e_3_1) { e_3 = { error: e_3_1 }; }
    finally {
        try {
            if (chs_1_1 && !chs_1_1.done && (_a = chs_1.return)) _a.call(chs_1);
        }
        finally { if (e_3) throw e_3.error; }
    }
    var p = 0;
    try {
        for (var x_1 = __values(x), x_1_1 = x_1.next(); !x_1_1.done; x_1_1 = x_1.next()) {
            var v = x_1_1.value;
            p = Math.max(p, Math.abs(v));
        }
    }
    catch (e_4_1) { e_4 = { error: e_4_1 }; }
    finally {
        try {
            if (x_1_1 && !x_1_1.done && (_b = x_1.return)) _b.call(x_1);
        }
        finally { if (e_4) throw e_4.error; }
    }
    if (p < 1e-4)
        return new Int16Array(0);
    var a = 0;
    while (Math.abs(x[a]) < p * .01)
        a++;
    a = Math.max(0, a - 32);
    var z = n;
    while (z > a + 1 && Math.abs(x[z - 1]) < p * .001)
        z--;
    var o = new Int16Array(z - a);
    for (var i = 0; i < o.length; i++)
        o[i] = Math.round(x[a + i] / p * 32000);
    var k = Math.min(64, o.length);
    for (var i = 0; i < k; i++)
        o[o.length - 1 - i] = o[o.length - 1 - i] * i / k;
    return o;
}
</script><script>var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var $ = function (i) { return document.getElementById(i); }, say = function (t, c) {
    if (c === void 0) { c = ''; }
    $('s').textContent = t;
    $('s').className = c;
}, wait = function (t) { return new Promise(function (r) { return setTimeout(r, t); }); };
var S = [], kit = true, H = null, busy = false;
var get = function (at, n) { return __awaiter(void 0, void 0, void 0, function () { var r, _a; return __generator(this, function (_b) {
    switch (_b.label) {
        case 0: return [4, fetch("/disk?at=".concat(at, "&n=").concat(n))];
        case 1:
            r = _b.sent();
            if (!r.ok)
                throw Error('The panel has no drive yet.');
            _a = Uint8Array.bind;
            return [4, r.arrayBuffer()];
        case 2: return [2, new (_a.apply(Uint8Array, [void 0, _b.sent()]))()];
    }
}); }); };
var put = function (at, data, tick) { return new Promise(function (ok, no) {
    var x = new XMLHttpRequest, d = new FormData;
    d.append('f', new Blob([data]));
    x.open('POST', '/disk?on=1&at=' + at);
    x.setRequestHeader('X-Rosetta', '1');
    x.upload.onprogress = function (e) { return tick && tick(e.loaded / e.total); };
    x.onload = function () { return x.status == 200 ? ok() : no(Error(x.responseText.trim())); };
    x.onerror = function () { return no(Error('Lost the panel. Try again.')); };
    x.send(d);
}); };
var kb = function (n) { return n > 1048576 ? (n / 1048576).toFixed(1) + ' MB' : Math.ceil(n / 1024) + ' KB'; };
function drive() {
    return __awaiter(this, void 0, void 0, function () {
        var r, any, f;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0: return [4, fetch('/scsi?on=1')];
                case 1:
                    r = _b.sent();
                    if (!r.ok)
                        throw Error('The drive does not start.');
                    return [4, get(0, 3 * CL)];
                case 2:
                    H = _b.sent();
                    if (!good(H)) {
                        any = H.some(function (x) { return x; });
                        H = blank();
                        if (any)
                            say('The drive holds something I can\'t read. Sending will replace it.', 'bad');
                    }
                    f = freeList(H).length;
                    $('bar').firstChild.style.width = 100 - 100 * f / (NC - 3) + '%';
                    $('free').textContent = kb(f * CL) + ' free of ' + kb(NC * CL);
                    (_a = $('v')).replaceChildren.apply(_a, __spreadArray([], __read(volumes(H).map(function (v) {
                        var l = document.createElement('li'), n = document.createElement('span'), b = document.createElement('button'), a = document.createElement('button');
                        l.style.gridTemplateColumns = '1fr auto auto';
                        n.textContent = v.name;
                        a.textContent = 'Load';
                        a.style.color = '#0a7d32';
                        b.textContent = 'Erase';
                        a.onclick = function () { return run(function () { return load(v); }); };
                        b.onclick = function () { if (b.dataset.sure) {
                            run(function () { return erase(v); });
                        }
                        else {
                            b.dataset.sure = 1;
                            b.textContent = 'Erase it?';
                            setTimeout(function () { delete b.dataset.sure; b.textContent = 'Erase'; }, 3000);
                        } };
                        l.append(n, a, b);
                        return l;
                    })), false));
                    return [2];
            }
        });
    });
}
function erase(v) {
    return __awaiter(this, void 0, void 0, function () {
        var dir, all, d, n, b;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0: return [4, get(v.dir * CL, CL)];
                case 1:
                    dir = _a.sent();
                    all = dir;
                    d = new DataView(H.buffer), n = d.getUint16(FAT + 2 * v.dir, true);
                    if (!(n > 2 && n < NC)) return [3, 3];
                    return [4, get(n * CL, CL)];
                case 2:
                    b = _a.sent();
                    all = new Uint8Array(2 * CL);
                    all.set(dir);
                    all.set(b, CL);
                    all = all.subarray(0, 24 * 512);
                    _a.label = 3;
                case 3:
                    dropVolume(H, v, all);
                    return [4, put(0, H)];
                case 4:
                    _a.sent();
                    return [4, drive()];
                case 5:
                    _a.sent();
                    say(v.name + ' is gone from the drive. What the S2000 has loaded still plays.');
                    return [2];
            }
        });
    });
}
function show() {
    var _a;
    $('kit').classList.toggle('l', kit);
    $('keys').classList.toggle('l', !kit);
    var n = 0;
    (_a = $('l')).replaceChildren.apply(_a, __spreadArray([], __read(S.map(function (s, i) {
        n += s.pcm.length * 2;
        var l = document.createElement('li'), p = document.createElement('i'), t = document.createElement('input'), z = document.createElement('i'), x = document.createElement('button');
        p.textContent = kit ? 'ABCD'[i >> 4] + String((i & 15) + 1).padStart(2, 0) : '';
        t.value = s.name;
        t.maxLength = 12;
        t.setAttribute('aria-label', 'Name');
        t.onchange = function () { t.value = s.name = clean(t.value); };
        z.textContent = (s.pcm.length / 44100).toFixed(1) + ' s';
        x.textContent = '\u2715';
        x.setAttribute('aria-label', 'Remove ' + s.name);
        x.onclick = function () { S.splice(i, 1); show(); };
        l.append(p, t, z, x);
        return l;
    })), false));
    $('go').disabled = busy || !S.length;
    $('go').textContent = S.length ? "Send and load (".concat(kb(n), ")") : 'Send and load';
}
$('kit').onclick = function () { kit = true; show(); };
$('keys').onclick = function () { kit = false; show(); };
$('f').onchange = function () { return __awaiter(void 0, void 0, void 0, function () {
    var fs, bad, C, _loop_1, fs_1, fs_1_1, f, e_1_1;
    var e_1, _a;
    return __generator(this, function (_b) {
        switch (_b.label) {
            case 0:
                fs = __spreadArray([], __read($('f').files), false);
                $('f').value = '';
                bad = [];
                C = window.OfflineAudioContext || window.webkitOfflineAudioContext;
                _loop_1 = function (f) {
                    var c_1, b_1, a, ch, i, pcm, e_2;
                    return __generator(this, function (_c) {
                        switch (_c.label) {
                            case 0:
                                if (S.length >= 64) {
                                    bad.push(f.name + ' (64 is the limit)');
                                    return [2, "continue"];
                                }
                                say('Reading ' + f.name);
                                _c.label = 1;
                            case 1:
                                _c.trys.push([1, 4, , 5]);
                                c_1 = new C(1, 1, 44100);
                                return [4, f.arrayBuffer()];
                            case 2:
                                b_1 = _c.sent();
                                return [4, new Promise(function (y, n) { var p = c_1.decodeAudioData(b_1, y, n); if (p && p.catch)
                                        p.catch(n); })];
                            case 3:
                                a = _c.sent(), ch = [];
                                for (i = 0; i < a.numberOfChannels; i++)
                                    ch.push(a.getChannelData(i));
                                pcm = tidy(ch);
                                if (!pcm.length)
                                    throw 0;
                                S.push({ name: clean(f.name.replace(/\.[^.]*$/, '')), pcm: pcm });
                                return [3, 5];
                            case 4:
                                e_2 = _c.sent();
                                bad.push(f.name);
                                return [3, 5];
                            case 5: return [2];
                        }
                    });
                };
                _b.label = 1;
            case 1:
                _b.trys.push([1, 6, 7, 8]);
                fs_1 = __values(fs), fs_1_1 = fs_1.next();
                _b.label = 2;
            case 2:
                if (!!fs_1_1.done) return [3, 5];
                f = fs_1_1.value;
                return [5, _loop_1(f)];
            case 3:
                _b.sent();
                _b.label = 4;
            case 4:
                fs_1_1 = fs_1.next();
                return [3, 2];
            case 5: return [3, 8];
            case 6:
                e_1_1 = _b.sent();
                e_1 = { error: e_1_1 };
                return [3, 8];
            case 7:
                try {
                    if (fs_1_1 && !fs_1_1.done && (_a = fs_1.return)) _a.call(fs_1);
                }
                finally { if (e_1) throw e_1.error; }
                return [7];
            case 8:
                if (!$('name').value && S[0])
                    $('name').value = S.length > 1 ? 'WIFI KIT' : S[0].name;
                say(bad.length ? 'Could not read: ' + bad.join(', ') : '', bad.length ? 'bad' : '');
                show();
                return [2];
        }
    });
}); };
function run(f) {
    return __awaiter(this, void 0, void 0, function () { var e_3; return __generator(this, function (_a) {
        switch (_a.label) {
            case 0:
                if (busy)
                    return [2];
                busy = true;
                show();
                _a.label = 1;
            case 1:
                _a.trys.push([1, 3, , 4]);
                return [4, f()];
            case 2:
                _a.sent();
                return [3, 4];
            case 3:
                e_3 = _a.sent();
                say(e_3.message || 'That did not work.', 'bad');
                return [3, 4];
            case 4:
                busy = false;
                show();
                return [2];
        }
    }); });
}
$('go').onclick = function () { return run(function () { return __awaiter(void 0, void 0, void 0, function () {
    var nm, old, n, k, slot, h, files, r, tot, done, _loop_2, _a, _b, p, e_4_1;
    var e_4, _c;
    return __generator(this, function (_d) {
        switch (_d.label) {
            case 0: return [4, drive()];
            case 1:
                _d.sent();
                nm = clean($('name').value || 'WIFI KIT'), old = volumes(H);
                n = nm, k = 2;
                while (old.some(function (v) { return v.name == n; }))
                    n = nm.slice(0, 10).trim() + ' ' + k++;
                slot = 0;
                while (old.some(function (v) { return v.slot == slot; }))
                    slot++;
                h = H.slice(), files = makeFiles(n, S, kit, 40 + slot * 8 % 80), r = addVolume(h, n, files), tot = r.pieces.reduce(function (s, p) { return s + p.data.length; }, 0);
                done = 0;
                _loop_2 = function (p) {
                    return __generator(this, function (_e) {
                        switch (_e.label) {
                            case 0: return [4, put(p.at, p.data, function (q) { return say("Sending ".concat(Math.round(100 * (done + q * p.data.length) / tot), " %")); })];
                            case 1:
                                _e.sent();
                                done += p.data.length;
                                return [2];
                        }
                    });
                };
                _d.label = 2;
            case 2:
                _d.trys.push([2, 7, 8, 9]);
                _a = __values(r.pieces), _b = _a.next();
                _d.label = 3;
            case 3:
                if (!!_b.done) return [3, 6];
                p = _b.value;
                return [5, _loop_2(p)];
            case 4:
                _d.sent();
                _d.label = 5;
            case 5:
                _b = _a.next();
                return [3, 3];
            case 6: return [3, 9];
            case 7:
                e_4_1 = _d.sent();
                e_4 = { error: e_4_1 };
                return [3, 9];
            case 8:
                try {
                    if (_b && !_b.done && (_c = _a.return)) _c.call(_a);
                }
                finally { if (e_4) throw e_4.error; }
                return [7];
            case 9: return [4, put(0, h)];
            case 10:
                _d.sent();
                H = h;
                return [4, drive()];
            case 11:
                _d.sent();
                return [4, load(volumes(H).find(function (v) { return v.slot == r.slot; }))];
            case 12:
                _d.sent();
                return [2];
        }
    });
}); }); };
var text = function () { return __awaiter(void 0, void 0, void 0, function () { var i, t, e_5; return __generator(this, function (_a) {
    switch (_a.label) {
        case 0:
            i = 0;
            _a.label = 1;
        case 1:
            if (!(i < 40)) return [3, 9];
            _a.label = 2;
        case 2:
            _a.trys.push([2, 5, , 6]);
            return [4, fetch('/akai?cdb=121200002400')];
        case 3: return [4, (_a.sent()).text()];
        case 4:
            t = (_a.sent()).split('\n');
            if (t[0] == 'ok' && t[4].length >= 72 && t[4].startsWith('52'))
                return [2, String.fromCharCode.apply(String, __spreadArray([], __read(hex(t[4].slice(6, 70))), false))];
            return [3, 6];
        case 5:
            e_5 = _a.sent();
            return [3, 6];
        case 6: return [4, wait(80)];
        case 7:
            _a.sent();
            _a.label = 8;
        case 8:
            i++;
            return [3, 1];
        case 9: throw Error('The S2000 does not answer. Is it on, with the 0.36 stick?');
    }
}); }); };
var until = function (f, ms) { return __awaiter(void 0, void 0, void 0, function () { var t0, t; return __generator(this, function (_a) {
    switch (_a.label) {
        case 0:
            t0 = Date.now();
            _a.label = 1;
        case 1: return [4, text()];
        case 2:
            t = _a.sent();
            if (f(t))
                return [2, t];
            return [4, wait(60)];
        case 3:
            _a.sent();
            _a.label = 4;
        case 4:
            if (Date.now() - t0 < ms) return [3, 1];
            _a.label = 5;
        case 5: return [2, null];
    }
}); }); };
var atHome = function (t) { return /^.{16}LOAD .{5} EDIT $/.test(t); };
function load(v) {
    return __awaiter(this, void 0, void 0, function () {
        var b, prog, e, w, key, wheel, stuck, i, _a, _b, _c, on, t, i, _d, _e, seen, t0, i, _f, _g, is, _h, _j, i, _k, _l;
        var _this = this;
        return __generator(this, function (_m) {
            switch (_m.label) {
                case 0: return [4, get(v.dir * CL, CL)];
                case 1:
                    b = _m.sent();
                    prog = '';
                    for (e = 0; e < CL; e += 24)
                        if (b[e + 16] == 0x70 || b[e + 16] == 0xF0) {
                            prog = dec(b.subarray(e, e + 12));
                            break;
                        }
                    w = new WebSocket('ws://' + location.hostname + ':81/');
                    return [4, new Promise(function (y, n) { w.onopen = y; w.onerror = function () { return n(Error('Lost the panel. Try again.')); }; })];
                case 2:
                    _m.sent();
                    key = function (k) { return __awaiter(_this, void 0, void 0, function () { return __generator(this, function (_a) {
                        switch (_a.label) {
                            case 0:
                                w.send(new Uint8Array([1, k, 1]));
                                return [4, wait(70)];
                            case 1:
                                _a.sent();
                                w.send(new Uint8Array([1, k, 0]));
                                return [4, wait(120)];
                            case 2:
                                _a.sent();
                                return [2];
                        }
                    }); }); }, wheel = function (n) { return __awaiter(_this, void 0, void 0, function () { return __generator(this, function (_a) {
                        switch (_a.label) {
                            case 0:
                                w.send(new Uint8Array([2, n & 255, 0]));
                                return [4, wait(220)];
                            case 1:
                                _a.sent();
                                return [2];
                        }
                    }); }); };
                    stuck = function () { return __awaiter(_this, void 0, void 0, function () { var _a, _b; return __generator(this, function (_c) {
                        switch (_c.label) {
                            case 0:
                                _a = Error;
                                _b = 'The S2000 shows something I did not expect: "';
                                return [4, text()];
                            case 1: throw _a.apply(void 0, [_b + (_c.sent()).replace(/ +/g, ' ').trim() + '". Load it by hand: LOAD, HDSK, ' + v.name + '.']);
                        }
                    }); }); };
                    _m.label = 3;
                case 3:
                    _m.trys.push([3, , 65, 66]);
                    say('Loading ' + v.name);
                    i = 0;
                    _m.label = 4;
                case 4:
                    _a = i < 8;
                    if (!_a) return [3, 6];
                    _b = atHome;
                    return [4, text()];
                case 5:
                    _a = !_b.apply(void 0, [_m.sent()]);
                    _m.label = 6;
                case 6:
                    if (!_a) return [3, 10];
                    return [4, key(5)];
                case 7:
                    _m.sent();
                    return [4, wait(150)];
                case 8:
                    _m.sent();
                    _m.label = 9;
                case 9:
                    i++;
                    return [3, 4];
                case 10:
                    _c = atHome;
                    return [4, text()];
                case 11:
                    if (!!_c.apply(void 0, [_m.sent()])) return [3, 13];
                    return [4, stuck()];
                case 12:
                    _m.sent();
                    _m.label = 13;
                case 13: return [4, key(8)];
                case 14:
                    _m.sent();
                    return [4, until(function (t) { return t.includes('HDSK'); }, 2000)];
                case 15:
                    if (!!(_m.sent())) return [3, 17];
                    return [4, stuck()];
                case 16:
                    _m.sent();
                    _m.label = 17;
                case 17: return [4, key(21)];
                case 18:
                    _m.sent();
                    return [4, until(function (t) { return t.startsWith('Partition Volume'); }, 6000)];
                case 19:
                    if (!!(_m.sent())) return [3, 21];
                    return [4, stuck()];
                case 20:
                    _m.sent();
                    _m.label = 21;
                case 21: return [4, key(21)];
                case 22:
                    _m.sent();
                    on = function (t) { return t.startsWith('Partition') && dec(enc(t.slice(20, 32))) == v.name; };
                    return [4, text()];
                case 23:
                    t = _m.sent();
                    if (!!on(t)) return [3, 30];
                    return [4, wheel(-60)];
                case 24:
                    _m.sent();
                    i = 0;
                    _m.label = 25;
                case 25:
                    _d = i < 101;
                    if (!_d) return [3, 27];
                    _e = on;
                    return [4, text()];
                case 26:
                    _d = !_e.apply(void 0, [t = _m.sent()]);
                    _m.label = 27;
                case 27:
                    if (!_d) return [3, 30];
                    return [4, wheel(1)];
                case 28:
                    _m.sent();
                    _m.label = 29;
                case 29:
                    i++;
                    return [3, 25];
                case 30:
                    if (!!on(t)) return [3, 32];
                    return [4, stuck()];
                case 31:
                    _m.sent();
                    _m.label = 32;
                case 32: return [4, key(16)];
                case 33:
                    _m.sent();
                    return [4, until(function (t) { return t.includes('Ent vol'); }, 3000)];
                case 34:
                    if (!!(_m.sent())) return [3, 36];
                    return [4, stuck()];
                case 35:
                    _m.sent();
                    _m.label = 36;
                case 36: return [4, key(21)];
                case 37:
                    _m.sent();
                    return [4, until(function (t) { return t.startsWith('Clear Mem') || t.startsWith('Loading'); }, 3000)];
                case 38:
                    t = _m.sent();
                    if (!(t && t.startsWith('Clear Mem'))) return [3, 40];
                    return [4, key($('clr').checked ? 9 : 21)];
                case 39:
                    _m.sent();
                    _m.label = 40;
                case 40:
                    seen = 0;
                    t0 = Date.now();
                    _m.label = 41;
                case 41: return [4, text()];
                case 42:
                    t = _m.sent();
                    if (t.startsWith('Loading'))
                        say('Loading ' + t.slice(16).trim());
                    if (t.includes('Ent vol')) {
                        if (++seen > 5)
                            return [3, 47];
                    }
                    else
                        seen = 0;
                    if (!(Date.now() - t0 > 180000 || /full|error|not enough/i.test(t))) return [3, 44];
                    return [4, stuck()];
                case 43:
                    _m.sent();
                    _m.label = 44;
                case 44: return [4, wait(250)];
                case 45:
                    _m.sent();
                    _m.label = 46;
                case 46: return [3, 41];
                case 47:
                    i = 0;
                    _m.label = 48;
                case 48:
                    _f = i < 8;
                    if (!_f) return [3, 50];
                    _g = atHome;
                    return [4, text()];
                case 49:
                    _f = !_g.apply(void 0, [_m.sent()]);
                    _m.label = 50;
                case 50:
                    if (!_f) return [3, 54];
                    return [4, key(5)];
                case 51:
                    _m.sent();
                    return [4, wait(150)];
                case 52:
                    _m.sent();
                    _m.label = 53;
                case 53:
                    i++;
                    return [3, 48];
                case 54:
                    is = function (t) { return t.startsWith(prog.padEnd(12)); };
                    _h = prog;
                    if (!_h) return [3, 56];
                    _j = is;
                    return [4, text()];
                case 55:
                    _h = !_j.apply(void 0, [_m.sent()]);
                    _m.label = 56;
                case 56:
                    if (!_h) return [3, 64];
                    return [4, wheel(-60)];
                case 57:
                    _m.sent();
                    return [4, wheel(-60)];
                case 58:
                    _m.sent();
                    i = 0;
                    _m.label = 59;
                case 59:
                    _k = i < 128;
                    if (!_k) return [3, 61];
                    _l = is;
                    return [4, text()];
                case 60:
                    _k = !_l.apply(void 0, [t = _m.sent()]);
                    _m.label = 61;
                case 61:
                    if (!_k) return [3, 64];
                    return [4, wheel(1)];
                case 62:
                    _m.sent();
                    _m.label = 63;
                case 63:
                    i++;
                    return [3, 59];
                case 64:
                    say(v.name + ' is on the pads.', 'ok');
                    return [3, 66];
                case 65:
                    w.close();
                    return [7];
                case 66: return [2];
            }
        });
    });
}
run(drive);
show();
</script></html>)WSOUN";
static const char WEB_FORM[] PROGMEM = R"WFORM(<!doctype html><html lang=en><meta charset=utf-8><script>(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1"><title>S2000 update</title>
<style>body{margin:0;padding:20px;background:#15171c;color:#e8e6e0;font:17px system-ui,sans-serif;max-width:480px}
input,button{display:block;width:100%;box-sizing:border-box;margin:14px 0;padding:14px;font:inherit;color:inherit;background:#262a33;border:1px solid #3a404c;border-radius:6px}
button{background:#5adc8c;color:#10130f}
button:disabled{opacity:.4}
progress{width:100%;height:20px}
a{color:#5adc8c}</style>
<h2>Update the panel</h2><p>Running now: __VER__ (slot __SLOT__)</p>
<input type=file id=f><button id=go disabled>Install</button><progress id=p max=1 value=0></progress><p id=s>Pick s2000_panel.ino.bin</p><p><a href="/">Back</a></p>
<script>var $ = function (i) { return document.getElementById(i); };
$('f').onchange = function () { $('go').disabled = !$('f').files.length; };
$('go').onclick = function () {
    var x = new XMLHttpRequest, d = new FormData;
    d.append('f', $('f').files[0]);
    $('go').disabled = true;
    $('s').textContent = 'Installing. Leave the power on.';
    x.upload.onprogress = function (e) { $('p').value = e.loaded / e.total; };
    x.onload = function () { $('s').textContent = x.responseText; $('go').disabled = x.status == 200; };
    x.onerror = function () { $('s').textContent = 'Lost the connection. The old version is still there.'; $('go').disabled = false; };
    x.open('POST', '/update?rosetta=1');
    x.setRequestHeader('X-Rosetta', '1');
    x.send(d);
};
</script></html>)WFORM";
static const char WEB_303[] PROGMEM = R"W303(<!doctype html><html lang=en><meta charset=utf-8><script>window.__CSSV=[["body",{"--print":"#121315","--on":"#ff2d46"}]];window.__CSSR=[["#strip b",[["font-size","13px"],["letter-spacing","1.6px"],["background","var(--mix)"],["-webkit-background-clip","text"],["background-clip","text"],["color","rgba(0,0,0,0)"]]],["#col i",[["width","26px"],["height","6px"],["border-radius","1px"],["background","var(--mix)"]]]];window.__TA=["body","#strip a,#strip button",".k","#wave",".lane",".key"];window.__GF=[[".r","",[1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1],0],["#list","",[1,1,1],5]];(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#1b1c1e">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000 bass line</title>
<style>*{box-sizing:border-box;-webkit-user-select:none;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
body{--print:#121315;--on:#ff2d46;margin:0;height:100vh;overflow:hidden;background:#111;color:var(--print);font:700 9px/1 "Helvetica Neue Condensed","Arial Narrow","Roboto Condensed",Arial,sans-serif;letter-spacing:.3px;touch-action:none;overscroll-behavior:none}
#rig{position:fixed;left:0;top:0;-webkit-transform-origin:0 0;transform-origin:0 0;display:grid;grid-template-rows:28px auto minmax(0,1fr) auto;gap:6px;padding:0 10px 7px 10px;padding:0 max(10px,env(safe-area-inset-right)) max(7px,env(safe-area-inset-bottom)) max(10px,env(safe-area-inset-left));background:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='600' height='200'%3E%3Cfilter id='n' x='0' y='0' width='1' height='1'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.006 .75' numOctaves='3' stitchTiles='stitch'/%3E%3CfeColorMatrix values='0 0 0 0 .1 0 0 0 0 .11 0 0 0 0 .13 0 0 0 1.1 -.4'/%3E%3C/filter%3E%3Crect width='600' height='200' filter='url(%23n)'/%3E%3C/svg%3E"),
 linear-gradient(103deg,#dfe2e5,#f6f7f8 14%,#ccd0d4 30%,#eceef0 46%,#bcc1c6 63%,#e8eaec 80%,#c6cacf)}
#rig.rot{-webkit-transform:rotate(90deg) translateY(-100%);transform:rotate(90deg) translateY(-100%);padding:0 10px 7px 10px;padding:0 max(10px,env(safe-area-inset-bottom)) max(7px,env(safe-area-inset-left)) max(10px,env(safe-area-inset-top))}
#strip{display:flex;align-items:center;gap:6px;white-space:nowrap;margin:0 -60px;padding:0 64px;background:#141516;color:#e4e6e8;box-shadow:0 1px 0 #fff}
#strip b{font-size:13px;letter-spacing:1.6px;background:var(--mix);-webkit-background-clip:text;-webkit-background-clip:text;background-clip:text;color:rgba(0,0,0,0)}
#strip>i{font:italic 700 13px Georgia,"Times New Roman",serif;letter-spacing:.2px}
#strip>i{margin:0 auto 0 4px}
#strip a,#strip button{color:#e4e6e8;background:#222427;font:inherit;text-decoration:none;font-size:9px;letter-spacing:1px;border:1px solid #74777a;padding:0 9px;height:24px;display:flex;align-items:center;justify-content:center;gap:6px;border-radius:2px;touch-action:none}
#strip button:active{background:#4a4d52}
#strip button:disabled{opacity:.45}
#strip .led{width:14px;height:6px;border-radius:2px}
#new{min-width:68px}
#clr{min-width:50px}
.n{display:flex;align-items:center;font-size:9px;letter-spacing:1px}
.n button{width:28px;padding:0!important;font:700 14px Arial,sans-serif!important}
.n span{margin-right:6px}
#len{width:24px;text-align:center;font-size:14px;letter-spacing:0}
.sm #strip{gap:4px}
.sm #strip a,.sm #strip button{padding:0 6px;letter-spacing:.5px}
.sm #col{font-size:0}
.nb #strip>i,.nb .n span{display:none}
.nb #strip b{margin-right:auto}
.nb #strip{gap:4px}
.nb #strip a,.nb #strip button{padding:0 6px;letter-spacing:.5px}
.sm #col i{width:20px}
#col i{width:26px;height:6px;border-radius:1px;background:var(--mix)}
[hidden]{display:none!important}
:focus-visible{outline:2px solid #2258c7;outline-offset:1px}
canvas{display:block;width:100%;height:100%}
.glass{background:#191a1b;padding:4px;border-radius:2px;box-shadow:inset 0 0 0 1px #000,0 1px 0 rgba(255,255,255,0.467);min-width:0;min-height:0}
#top{display:grid;grid-template-columns:minmax(104px,1.6fr) 46px minmax(0,6fr) minmax(0,2.2fr);gap:8px;height:80px}
.box{display:grid;grid-auto-flow:column;grid-auto-columns:minmax(0,1fr);border:1px solid var(--print);border-radius:3px;padding-top:4px}
.k{display:flex;flex-direction:column;align-items:center;gap:1px;cursor:ns-resize;touch-action:none;min-width:0}
.k span{white-space:nowrap}
.k div{position:relative;width:62px;height:62px;display:grid;place-items:center}
.k svg{position:absolute;top:0;right:0;bottom:0;left:0;width:100%;height:100%;stroke:var(--print);stroke-width:1.1}
.k svg text{font:700 7px Arial,sans-serif;stroke:none;fill:var(--print);text-anchor:middle}
.k i{width:38px;height:38px;border-radius:50%;background:repeating-conic-gradient(#0d0e0f 0 8deg,#34363a 8deg 15deg);box-shadow:0 3px 4px rgba(0,0,0,0.533);display:grid;place-items:center}
.k b,.k u{position:absolute;left:50%;top:50%}
.k b{width:27px;height:27px;margin:-13.5px;border-radius:50%;box-shadow:0 0 0 1px #000;background:conic-gradient(#fff,#a9aeb3 10%,#eef0f1 22%,#8f959a 36%,#f4f5f6 50%,#a3a8ad 60%,#eceeef 72%,#8d9398 86%,#fff)}
.k u{width:3px;height:13px;margin:-13.5px -1.5px 0;-webkit-transform-origin:50% 13.5px;transform-origin:50% 13.5px;background:#0b0c0d;border-radius:1px}
.k.big i{width:44px;height:44px;background:repeating-conic-gradient(#0d0e0f 0 6deg,#2c2e31 6deg 12deg)}
.k.big b{width:33px;height:33px;margin:-16.5px}
.k.big u{height:16px;margin-top:-16.5px;-webkit-transform-origin:50% 16.5px;transform-origin:50% 16.5px}
#wave{border:0;background:none;font:inherit;color:inherit;padding:4px 0 0;display:grid;grid-template-columns:1fr 16px;grid-template-rows:auto 1fr 1fr;gap:3px 5px;align-items:center;touch-action:none}
#wave>b{grid-column:1/3;text-align:center}
#wave svg{width:22px;height:12px;fill:none;stroke:var(--print);stroke-width:2}
#slot{grid-column:2;grid-row:2/4;width:14px;height:46px;background:#101112;border-radius:2px;box-shadow:0 1px 0 rgba(255,255,255,0.533);padding:2px}
#slot:after{content:"";display:block;height:20px;border-radius:1px;background:repeating-linear-gradient(#4b4d50 0 2px,#17181a 2px 4px);box-shadow:0 0 0 1px #000;-webkit-transition:-webkit-transform .08s;transition:transform .08s}
#wave[aria-checked=true] #slot:after{-webkit-transform:translateY(22px);transform:translateY(22px)}
#seq{display:grid;grid-template-columns:40px minmax(0,1fr);grid-template-rows:18px minmax(0,1fr) repeat(3,28px);gap:0;min-height:0}
.t{align-self:center;white-space:nowrap;line-height:1.35}
.r{display:grid;grid-template-columns:repeat(16,minmax(0,1fr));padding:0 4px;min-width:0}
#lamps{align-items:end;padding-bottom:3px}
#lamps div{display:flex;align-items:center;justify-content:center;gap:4px}
.led{display:block;width:8px;height:8px;border-radius:50%;background:#3a3d41;box-shadow:inset 0 1px 1px rgba(0,0,0,0.667),0 0 0 1px rgba(0,0,0,0.6)}
.led.on{background:radial-gradient(#fff 12%,var(--on) 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px var(--on)}
.f .led{width:24px;width:min(24px,52%);height:7px;border-radius:2px}
.f .led.on{background:linear-gradient(90deg,var(--on),#fff 50%,var(--on))}
.two .led{width:34%}
.f.lit{background:linear-gradient(#fff,color-mix(in srgb,var(--on) 45%,#e4e6e8))}
#lamps{--on:#ff2d46}
.oct .led{--on:#ffb300}
.oct .led:first-child{--on:#2f7dff}
.oct .f{--on:#ffb300}
.oct .f.lo{--on:#2f7dff}
.acc{--on:#ff1f5a}
.sld{--on:#00c2b2}
#pats{--on:#8a4dff}
#play{--on:#1fca4f}
#out{--on:#1fca4f}
#lamps div.now{color:#fff}
#lamps div.now{background:#121315;border-radius:2px;box-shadow:0 0 0 2px #121315}
#lcdbox{position:relative}
#lanes{position:absolute;top:4px;right:0;bottom:4px;left:0}
.lane{touch-action:none;cursor:ns-resize}
.key{border:0;background:none;font:inherit;color:inherit;letter-spacing:inherit;padding:3px 2px;min-width:0;touch-action:none;display:grid}
.f{display:flex;align-items:center;justify-content:center;gap:5px;border-radius:2px;background:linear-gradient(#f4f5f6,#d3d6d9 30%,#aeb3b8);box-shadow:inset 0 1px 0 #fff,inset 1px 0 0 rgba(255,255,255,0.6),0 0 0 1px #2a2c2f,0 2px 3px rgba(0,0,0,0.467);min-width:0}
.key:disabled{opacity:.45}
.key:active .f,.key.d .f{background:#a3a8ad;box-shadow:inset 0 2px 3px rgba(0,0,0,0.4),0 0 0 1px #333}
.r .key:nth-child(4n+1){padding-left:4px}
.r .key:nth-child(4n){padding-right:4px}
.x{opacity:.35}
#bar{display:flex;gap:5px;border-top:1px solid var(--print);padding-top:4px}
#bar .key{flex:1;grid-template-rows:9px 24px;gap:3px;padding:0 1px;text-align:center;white-space:nowrap}
#play{flex:0 0 76px!important}
.grp{display:flex;flex:1;border-left:1px solid var(--print);padding-left:4px;min-width:0}
#pats .key{min-width:0}
#pats .key:nth-child(4n):not(:last-child){margin-right:5px}
#box{position:absolute;left:0;right:0;bottom:0;top:28px;padding:8px 14px;background:inherit;display:grid;grid-template-rows:auto minmax(0,1fr);gap:8px}
#head{display:flex;align-items:center;gap:12px}
#say{margin:0;flex:1;font-size:12px;line-height:1.3;letter-spacing:0}
#say.bad{color:#b3001b}
#shut{width:84px;height:34px;padding:0}
#list{overflow-y:auto;touch-action:pan-x pan-y;overscroll-behavior:contain;background:#141516;border-radius:3px;padding:6px;display:grid;grid-template-columns:repeat(3,minmax(0,1fr));grid-auto-rows:38px;gap:5px;align-content:start}
#list button{--on:#1fca4f;display:flex;align-items:center;gap:8px;padding:0 9px;border:0;border-radius:2px;background:#2a2c30;color:#eceef0;font:700 12px/1 Arial,sans-serif;text-align:left;touch-action:pan-x pan-y;min-width:0}
#list button:disabled{opacity:.5}
#list .led{width:14px;height:7px;border-radius:2px;flex:none}
#list em{margin-left:auto;font:700 9px Arial,sans-serif;color:#9a9da1}
#list span+span{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
@media(min-width:1000px) and (min-height:520px){#box{top:36px}
body{font-size:12px}
#rig{grid-template-rows:36px auto minmax(0,1fr) auto;gap:12px}
#strip b,#strip>i{font-size:19px!important}
#strip a,#strip button,.n{font-size:11px}
#strip a,#strip button{height:28px}
#new{min-width:84px}
#clr{min-width:62px}
#play{flex-basis:130px!important}
#top{height:118px}
.k div{width:94px;height:94px}
.k i{width:58px;height:58px}
.k b{width:42px;height:42px;margin:-21px}
.k u{width:4px;height:20px;margin:-21px -2px 0;-webkit-transform-origin:50% 21px;transform-origin:50% 21px}
.k.big i{width:68px;height:68px}
.k.big b{width:52px;height:52px;margin:-26px}
.k.big u{height:25px;margin-top:-26px;-webkit-transform-origin:50% 26px;transform-origin:50% 26px}
#seq{grid-template-columns:56px minmax(0,1fr);grid-template-rows:24px minmax(0,1fr) repeat(3,42px)}
.led{width:10px;height:10px}
#bar .key{grid-template-rows:12px 34px}
#len{width:30px;font-size:17px}
#slot{height:70px}
#slot:after{height:32px}
#wave[aria-checked=true] #slot:after{-webkit-transform:translateY(34px);transform:translateY(34px)}}
@supports not (--a:0){#lamps .led.on{background:radial-gradient(#fff 12%,#ff2d46 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #ff2d46}
#lamps .f .led.on{background:linear-gradient(90deg,#ff2d46,#fff 50%,#ff2d46)}
#lamps .f.lit{background:linear-gradient(#fff,#f0939f)}
.oct .led.on{background:radial-gradient(#fff 12%,#ffb300 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #ffb300}
.oct .f .led.on{background:linear-gradient(90deg,#ffb300,#fff 50%,#ffb300)}
.oct .f.lit{background:linear-gradient(#fff,#f0cf80)}
.acc .led.on{background:radial-gradient(#fff 12%,#ff1f5a 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #ff1f5a}
.acc .f .led.on{background:linear-gradient(90deg,#ff1f5a,#fff 50%,#ff1f5a)}
.acc .f.lit{background:linear-gradient(#fff,#f08ca8)}
.sld .led.on{background:radial-gradient(#fff 12%,#00c2b2 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #00c2b2}
.sld .f .led.on{background:linear-gradient(90deg,#00c2b2,#fff 50%,#00c2b2)}
.sld .f.lit{background:linear-gradient(#fff,#7dd6d0)}
#pats .led.on{background:radial-gradient(#fff 12%,#8a4dff 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #8a4dff}
#pats .f .led.on{background:linear-gradient(90deg,#8a4dff,#fff 50%,#8a4dff)}
#pats .f.lit{background:linear-gradient(#fff,#bca1f2)}
#play .led.on{background:radial-gradient(#fff 12%,#1fca4f 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #1fca4f}
#play .f .led.on{background:linear-gradient(90deg,#1fca4f,#fff 50%,#1fca4f)}
#play .f.lit{background:linear-gradient(#fff,#8bd9a3)}
#out .led.on{background:radial-gradient(#fff 12%,#1fca4f 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #1fca4f}
#out .f .led.on{background:linear-gradient(90deg,#1fca4f,#fff 50%,#1fca4f)}
#out .f.lit{background:linear-gradient(#fff,#8bd9a3)}
#list button .led.on{background:radial-gradient(#fff 12%,#1fca4f 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #1fca4f}
#list button .f .led.on{background:linear-gradient(90deg,#1fca4f,#fff 50%,#1fca4f)}
#list button .f.lit{background:linear-gradient(#fff,#8bd9a3)}
.oct .led.on:first-child{background:radial-gradient(#fff 12%,#2f7dff 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #2f7dff}
.oct .f .led.on:first-child{background:linear-gradient(90deg,#2f7dff,#fff 50%,#2f7dff)}
.oct .f.lit.lo{background:linear-gradient(#fff,#93b7f2)}}
@supports not (display:grid){#lamps,#scope{-webkit-transform:translateZ(0)}}
@supports not (display:grid){#rig{display:-webkit-flex;display:flex;-webkit-flex-direction:column;flex-direction:column}
#rig>*{-webkit-flex:none;flex:none}
#rig>*+*{margin-top:6px}
#strip{height:28px}
#seq{-webkit-flex:1;flex:1;min-height:0;position:relative}
#top{display:-webkit-flex;display:flex}
#top>*{-webkit-flex:none;flex:none;margin-left:8px}
#top>:first-child{margin-left:0;-webkit-flex:1.6 1 0px;flex:1.6 1 0px;min-width:104px}
#top>#wave{width:46px}
#top>#k1{-webkit-flex:6 1 0px;flex:6 1 0px;min-width:0}
#top>#k2{-webkit-flex:2.2 1 0px;flex:2.2 1 0px;min-width:0}
.box{display:-webkit-flex;display:flex}
.box>*{-webkit-flex:1 1 0px;flex:1 1 0px;min-width:0}
.k div,.k i{display:-webkit-flex;display:flex;-webkit-align-items:center;align-items:center;-webkit-justify-content:center;justify-content:center}
#wave{display:-webkit-flex;display:flex;-webkit-flex-direction:column;flex-direction:column;position:relative;padding-right:21px}
#wave>b{text-align:center;margin-bottom:3px}
#wave svg{-webkit-flex:1 1 0px;flex:1 1 0px;min-height:0;margin:0 auto}
#slot{position:absolute;right:0;top:60%;margin-top:-23px}
#seq>*{position:absolute;margin:0}
#seq>:nth-child(odd){left:0;width:40px;display:-webkit-flex;display:flex;-webkit-align-items:center;align-items:center}
#seq>:nth-child(even){left:40px;right:0}
#seq>:nth-child(1),#seq>:nth-child(2){top:0;height:18px}
#seq>:nth-child(3),#seq>:nth-child(4){top:18px;bottom:84px}
#seq>:nth-child(5),#seq>:nth-child(6){bottom:56px;height:28px}
#seq>:nth-child(7),#seq>:nth-child(8){bottom:28px;height:28px}
#seq>:nth-child(9),#seq>:nth-child(10){bottom:0;height:28px}
#lamps{-webkit-align-items:flex-end;align-items:flex-end}
.key{display:-webkit-flex;display:flex;-webkit-flex-direction:column;flex-direction:column}
.key>.f{-webkit-flex:1;flex:1}
#bar .key>.f{-webkit-flex:none;flex:none;height:24px;margin-top:3px}
#box{display:-webkit-flex;display:flex;-webkit-flex-direction:column;flex-direction:column}
#box>#list{-webkit-flex:1;flex:1;min-height:0}
#box>*+*{margin-top:8px}
#list button{height:38px}
@media(min-width:1000px) and (min-height:520px){#rig>*+*{margin-top:12px}
#strip{height:36px}
#seq>:nth-child(odd){width:56px}
#seq>:nth-child(even){left:56px}
#seq>:nth-child(1),#seq>:nth-child(2){height:24px}
#seq>:nth-child(3),#seq>:nth-child(4){top:24px;bottom:126px}
#seq>:nth-child(5),#seq>:nth-child(6){bottom:84px;height:42px}
#seq>:nth-child(7),#seq>:nth-child(8){bottom:42px;height:42px}
#seq>:nth-child(9),#seq>:nth-child(10){bottom:0;height:42px}
#bar .key>.f{height:34px}
#slot{margin-top:-35px}}}
@supports not (background:conic-gradient(red,red)){.k i{background:radial-gradient(#34363a,#0d0e0f)}
.k b{background:radial-gradient(circle at 40% 35%,#fff,#dfe2e5 35%,#9aa0a5)}}
#df{--on:#ff3030}
#top.dfo>:not(#k3){display:none}
#k3[hidden]{display:none}
#k3{grid-column:1/-1;grid-template-columns:repeat(5,minmax(0,1fr)) auto;grid-auto-flow:row;-webkit-animation:drop .2s ease-out;animation:drop .2s ease-out;--on:#ff3030}
@-webkit-keyframes drop{from{-webkit-transform:translateY(-30px);transform:translateY(-30px);opacity:0}}
@keyframes drop{from{-webkit-transform:translateY(-30px);transform:translateY(-30px);opacity:0}}
#dfk{display:flex;gap:6px;align-items:center;padding:0 8px 0 4px}
#dfk .key{width:66px;grid-template-rows:9px 24px;gap:3px;text-align:center;white-space:nowrap}
.sm #dfk .key{width:56px}
.sm #strip{gap:3px}
.sm #strip a,.sm #strip button{padding:0 4px;letter-spacing:.2px}
@supports not (display:grid){#top>#k3{-webkit-flex:1 1 0px;flex:1 1 0px;margin-left:0}
#k3>#dfk{-webkit-flex:none;flex:none}
#dfk .key{display:block}
#dfk .f{height:24px;margin-top:3px}}
@supports not (--a:0){body{color:#121315}
.box{border:1px solid #121315}
.k svg{stroke:#121315}
.k svg text{fill:#121315}
#wave svg{stroke:#121315}
.led.on{background:radial-gradient(#fff 12%,#ff2d46 55%);box-shadow:0 0 0 1px rgba(0,0,0,0.467),0 0 9px 2px #ff2d46}
.f .led.on{background:linear-gradient(90deg,#ff2d46,#fff 50%,#ff2d46)}
.f.lit{background:linear-gradient(#fff,color-mix(in srgb,#ff2d46 45%,#e4e6e8))}
#bar{border-top:1px solid #121315}
.grp{border-left:1px solid #121315}}
@supports not (display:grid){#strip>*+*{margin-left:6px}
#strip a>*+*,#strip button>*+*{margin-left:6px}
.k>*+*{margin-top:1px}
#lamps div>*+*{margin-left:4px}
.f>*+*{margin-left:5px}
#bar>*+*{margin-left:5px}
#head>*+*{margin-left:12px}
#list button>*+*{margin-left:8px}
#dfk>*+*{margin-left:6px}
.r{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.r>*:nth-child(16n+1){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+2){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+3){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+4){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+5){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+6){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+7){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+8){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+9){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+10){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+11){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+12){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+13){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+14){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+15){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(16n+16){width:calc((100% - 0px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#list{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#list>*:nth-child(3n+1){width:calc((100% - 10px) * 0.33333);-webkit-flex:none;flex:none;margin-right:5px;margin-top:0;margin-left:0}
#list>*:nth-child(3n+2){width:calc((100% - 10px) * 0.33333);-webkit-flex:none;flex:none;margin-right:5px;margin-top:0;margin-left:0}
#list>*:nth-child(3n+3){width:calc((100% - 10px) * 0.33333);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#list>*:nth-child(n+4){margin-top:5px}
@media(min-width:1000px) and (min-height:520px){#seq{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#seq>*:nth-child(2n+1){width:56px;-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#seq>*:nth-child(2n+2){width:calc((100% - 56px) * 1);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}}
#k3{display:-webkit-flex;display:flex}
#k3>*:nth-child(1){-webkit-flex:1 1 0px;flex:1 1 0px;min-width:0;margin-right:0}
#k3>*:nth-child(2){-webkit-flex:1 1 0px;flex:1 1 0px;min-width:0;margin-right:0}
#k3>*:nth-child(3){-webkit-flex:1 1 0px;flex:1 1 0px;min-width:0;margin-right:0}
#k3>*:nth-child(4){-webkit-flex:1 1 0px;flex:1 1 0px;min-width:0;margin-right:0}
#k3>*:nth-child(5){-webkit-flex:1 1 0px;flex:1 1 0px;min-width:0;margin-right:0}
#k3>*:nth-child(6){-webkit-flex:none;flex:none;min-width:0}}</style>
<body><div id=rig>
<div id=strip><b>ROSETTA</b><i>Bass Line</i><div class=n><span>STEPS</span><button id=less aria-label="One step less">&minus;</button><output id=len></output><button id=more aria-label="One step more">+</button></div>
<button id=new><span>NEW RIFF</span></button><button id=clr><span>CLEAR</span></button><button id=out>S2000 OUT<span class=led></span></button><button id=snd>SOUND</button><button id=df aria-label=Devilfish aria-pressed=false aria-expanded=false><span id=dft>DEVILFISH</span><span class=led></span></button><span id=rsslot></span><button id=col aria-label="Next colour">COLOUR<i></i></button><a id=back href="/" hidden>PADS</a></div>
<div id=top><div class=glass><canvas id=scope aria-label="The wave"></canvas></div>
<button id=wave role=switch aria-label="Square wave"><b>WAVE</b><svg viewBox="0 0 24 14"><path d="M1 13L12 1V13L23 1V13"/></svg><svg viewBox="0 0 24 14" style="grid-column:1"><path d="M1 13V1H8V13H16V1H23V13"/></svg><span id=slot></span></button>
<div class=box id=k1></div><div class=box id=k2></div><div class=box id=k3 hidden role=group aria-label=Devilfish><div id=dfk><button id=dfon class=key aria-pressed=false>DEVILFISH<span class=f><span class=led></span></span></button><button id=dfoff class=key>CLASSIC<span class=f><span class=led></span></span></button><button id=dfx class=key>CLOSE<span class=f></span></button></div></div></div>
<div id=seq></div>
<div id=bar><button id=play class=key aria-pressed=false aria-label="Run or stop">RUN / STOP<span class=f><span class=led></span></span></button><div class=grp id=pats role=group aria-label=Pattern></div></div>
<div id=box role=dialog aria-label="Sounds on the S2000" hidden><div id=head><p id=say role=status></p><button id=shut class=key><span class=f>CLOSE</span></button></div><div id=list></div></div>
</div><script>var __assign = (this && this.__assign) || function () {
    __assign = Object.assign || function(t) {
        for (var s, i = 1, n = arguments.length; i < n; i++) {
            s = arguments[i];
            for (var p in s) if (Object.prototype.hasOwnProperty.call(s, p))
                t[p] = s[p];
        }
        return t;
    };
    return __assign.apply(this, arguments);
};
var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var e_1, _a;
if (!(window.CSS && CSS.supports && CSS.supports('background', 'conic-gradient(red,red)'))) {
    var pic = function (f) { var c = document.createElement('canvas'); c.width = c.height = 160; var x = c.getContext('2d'); for (var d = 0; d < 360; d += .5) {
        x.beginPath();
        x.moveTo(80, 80);
        x.arc(80, 80, 120, (d - 90.3) * Math.PI / 180, (d - 89.2) * Math.PI / 180);
        x.closePath();
        x.fillStyle = f(d);
        x.fill();
    } return 'url(' + c.toDataURL() + ') center/100% 100%'; };
    var rgb_1 = function (h) { return [1, 3, 5].map(function (i) { return parseInt(h.substr(i, 2), 16); }); }, mix_1 = function (a, b, k) { return 'rgb(' + a.map(function (v, i) { return Math.round(v + (b[i] - v) * k); }) + ')'; };
    var cap_1 = [[0, '#ffffff'], [36, '#a9aeb3'], [79.2, '#eef0f1'], [129.6, '#8f959a'], [180, '#f4f5f6'], [216, '#a3a8ad'], [259.2, '#eceeef'], [309.6, '#8d9398'], [360, '#ffffff']];
    var silver = function (d) { var i = 0; while (cap_1[i + 1][0] < d)
        i++; var a = cap_1[i], b = cap_1[i + 1]; return mix_1(rgb_1(a[1]), rgb_1(b[1]), (d - a[0]) / (b[0] - a[0])); };
    var st = document.createElement('style');
    st.textContent = '.k i{background:' + pic(function (d) { return d % 15 < 8 ? '#0d0e0f' : '#34363a'; }) + '}.k.big i{background:' + pic(function (d) { return d % 12 < 6 ? '#0d0e0f' : '#2c2e31'; }) + '}.k b{background:' + pic(silver) + '}';
    document.head.appendChild(st);
}
var $ = function (i) { return document.getElementById(i); }, el = function (t, c, p) { var e = document.createElement(t); if (c)
    e.className = c; if (p)
    p.append(e); return e; };
var SLOW = !(window.CSS && CSS.supports && CSS.supports('display', 'grid'));
var keep = function (k, v) { try {
    return v === undefined ? localStorage[k] : localStorage[k] = v;
}
catch (e) { } };
var NN = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B', "C'"], LOW = 36;
var rot = false;
var pt = function (e) { return rot ? [e.clientY, innerWidth - e.clientX] : [e.clientX, e.clientY]; };
function size() {
    var e_2, _a;
    rot = innerHeight > innerWidth;
    var w = rot ? innerHeight : innerWidth, h = rot ? innerWidth : innerHeight;
    $('rig').className = (rot ? 'rot' : '') + (w < 800 ? ' sm' : '') + (w < 1000 ? ' nb' : '');
    $('rig').style.width = w + 'px';
    $('dft').textContent = w < 800 ? 'DF' : 'DEVILFISH';
    $('rig').style.height = h + 'px';
    try {
        for (var _b = __values([$('scope'), $('lcd')]), _c = _b.next(); !_c.done; _c = _b.next()) {
            var c = _c.value;
            c.d = w > 1000 && h > 519 ? 3 : 2;
            c.nx = c.clientWidth / c.d | 0;
            c.ny = c.clientHeight / c.d | 0;
            c.width = c.nx * 4;
            c.height = c.ny * 4;
        }
    }
    catch (e_2_1) { e_2 = { error: e_2_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_2) throw e_2.error; }
    }
    steps();
}
var K = [['TUNE', 'tune', .5, function (v) { var n = Math.round(v * 24 - 12); return n > 0 ? '+' + n : n; }], ['CUTOFF', 'cut', .38], ['RESO', 'res', .7], ['ENV MOD', 'env', .55], ['DECAY', 'dec', .4], ['ACCENT', 'acc', .6], ['TEMPO', 'bpm', .5, function (v) { return bpm(v); }], ['VOLUME', 'vol', .7],
    ['ACC DECAY', 'adc', .4, 0, 'k3'], ['SLIDE', 'sld', .625, 0, 'k3'], ['SOFT ATK', 'atk', 0, 0, 'k3'], ['TRACK', 'trk', .5, 0, 'k3'], ['DRIVE', 'drv', 0, 0, 'k3']];
var bpm = function (v) { return Math.round(60 + v * 130); };
var S = null;
var read = function (t) { var n = t.trim().split(/\s+/).map(function (x) { var m = /^(\d+)([ud]?)(a?)(s?)$/.exec(x); return x[0] == '~' ? { on: 2, p: 0, o: 0, a: 0, s: x[1] == 's' ? 1 : 0 } : m ? { on: 1, p: +m[1], o: m[2] == 'u' ? 1 : m[2] == 'd' ? -1 : 0, a: m[3] ? 1 : 0, s: m[4] ? 1 : 0 } : { on: 0, p: 0, o: 0, a: 0, s: 0 }; }); while (n.length < 16)
    n.push({ on: 0, p: 0, o: 0, a: 0, s: 0 }); return { len: 16, n: n }; };
var FIRST = __spreadArray(['0a ~ 12s 0 - 3 0as 10d 0 - 0ua 0 7s 5 3a ~', '0 - 0u 0a - 0s 7 - 0a 10 - 0us 0 - 3a 1', '0a ~ ~ 3 5 - 0ua - 7as 10 ~ - 0 3s 5 0ua', '5a - 5 5us 5 - 8a 5 3s 5 - 12 5a 1s 0 -'], __read(Array(12).fill('')), false);
var fresh = function () { return ({ k: Object.fromEntries(K.map(function (k) { return [k[1], k[2]]; })), w: 0, df: 0, pat: 0, out: 0, p: FIRST.map(read) }); };
function load() {
    var e_3, _a;
    var f = fresh();
    try {
        var o = JSON.parse(keep('303') || 'null');
        if (!o)
            return f;
        try {
            for (var K_1 = __values(K), K_1_1 = K_1.next(); !K_1_1.done; K_1_1 = K_1.next()) {
                var k = K_1_1.value;
                if (o.k[k[1]] >= 0 && o.k[k[1]] <= 1)
                    f.k[k[1]] = o.k[k[1]];
            }
        }
        catch (e_3_1) { e_3 = { error: e_3_1 }; }
        finally {
            try {
                if (K_1_1 && !K_1_1.done && (_a = K_1.return)) _a.call(K_1);
            }
            finally { if (e_3) throw e_3.error; }
        }
        f.w = o.w ? 1 : 0;
        f.df = o.df ? 1 : 0;
        f.out = o.out ? 1 : 0;
        if (o.pat >= 0 && o.pat < 16)
            f.pat = o.pat | 0;
        if (Array.isArray(o.p) && (o.p.length == 8 || o.p.length == 16) && o.p.every(function (p) { return p.len > 0 && p.len < 17 && p.n.length == 16 && p.n.every(function (s) { return [0, 1, 2].includes(s.on) && s.p >= 0 && s.p < 13 && Math.abs(s.o) < 2; }); }))
            f.p = __spreadArray(__spreadArray([], __read(o.p), false), __read(f.p.slice(o.p.length)), false);
    }
    catch (e) { }
    return f;
}
S = load();
var later;
var save = function () { toPanel(); clearTimeout(later); later = setTimeout(function () { return keep('303', JSON.stringify(S)); }, 300); }, pat = function () { return S.p[S.pat]; };
var SCALE = '<svg viewBox="0 0 62 62">' + Array.from({ length: 11 }, function (_, i) { var a = (i * 28 - 140) * Math.PI / 180, x = function (r) { return 31 + Math.sin(a) * r; }, y = function (r) { return 31 - Math.cos(a) * r; }; return "<path d=\"M".concat(x(23.5), " ").concat(y(23.5), "L").concat(x(i % 5 ? 26 : 27.5), " ").concat(y(i % 5 ? 26 : 27.5), "\"/>"); }).join('') + '</svg>';
K.forEach(function (_a, i) {
    var _b = __read(_a, 5), name = _b[0], key = _b[1], def = _b[2], text = _b[3], box = _b[4];
    var d = el('div', 'k' + (i == 6 || i == 7 ? ' big' : ''), $(box || (i > 5 ? 'k2' : 'k1'))), s = el('span', '', d), n = el('div', '', d);
    n.innerHTML = SCALE + '<i></i><b></b><u></u>';
    s.textContent = name;
    d.tabIndex = 0;
    d.setAttribute('role', 'slider');
    d.setAttribute('aria-label', name);
    d.setAttribute('aria-valuemin', 0);
    d.setAttribute('aria-valuemax', 100);
    var set = function (v) { S.k[key] = Math.min(1, Math.max(0, v)); show(); live(); save(); if (box)
        dfTurn(); }, show = function () { var v = S.k[key], o = text ? text(v) : Math.round(v * 100); n.querySelector('i').style.transform = n.querySelector('u').style.transform = 'rotate(' + (v * 280 - 140) + 'deg)' + (SLOW ? ' translateZ(0)' : ''); s.textContent = d.classList.contains('d') || key == 'bpm' ? name + ' ' + o : name; d.setAttribute('aria-valuenow', Math.round(v * 100)); d.setAttribute('aria-valuetext', o); };
    var y = null, tapped = 0;
    d.onpointerdown = function (e) { e.preventDefault(); d.setPointerCapture(e.pointerId); if (e.timeStamp - tapped < 300)
        set(def); tapped = e.timeStamp; y = pt(e); d.classList.add('d'); show(); };
    d.onpointermove = function (e) { if (!y)
        return; var p = pt(e); set(S.k[key] + ((y[1] - p[1]) + (p[0] - y[0]) * .5) / 170); y = p; };
    d.onpointerup = d.onpointercancel = function () { y = null; d.classList.remove('d'); show(); };
    d.addEventListener('wheel', function (e) { e.preventDefault(); set(S.k[key] + (e.deltaY < 0 ? .02 : -.02)); }, { passive: false });
    d.onkeydown = function (e) { var u = { ArrowUp: .02, ArrowRight: .02, ArrowDown: -.02, ArrowLeft: -.02 }[e.key]; if (u) {
        e.preventDefault();
        set(S.k[key] + u);
    } };
    show();
});
$('wave').onclick = function () { S.w ^= 1; waves(); live(); save(); pick(); };
var waves = function () { return $('wave').setAttribute('aria-checked', !!S.w); };
function devil(on) { S.df = on ? 1 : 0; lampDF(); delete sent[75]; live(); save(); toPanel(); dfProg(); }
function lampDF() {
    var e_4, _a;
    try {
        for (var _b = __values([$('df'), $('dfon')]), _c = _b.next(); !_c.done; _c = _b.next()) {
            var b = _c.value;
            b.setAttribute('aria-pressed', !!S.df);
            b.querySelector('.led').classList.toggle('on', !!S.df);
        }
    }
    catch (e_4_1) { e_4 = { error: e_4_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_4) throw e_4.error; }
    }
    lit($('dfon'), [!!S.df]);
    $('dfoff').querySelector('.led').classList.toggle('on', !S.df);
    lit($('dfoff'), [!S.df]);
}
function drawer(open) { $('top').classList.toggle('dfo', open); $('k3').hidden = !open; $('df').setAttribute('aria-expanded', open); }
var dfT = 0;
function dfTurn() { if (!S.df)
    devil(1); clearTimeout(dfT); dfT = setTimeout(dfProg, 400); }
$('df').onclick = function () { return drawer($('k3').hidden); };
$('dfx').onclick = function () { return drawer(false); };
$('dfon').onclick = function () { return devil(!S.df); };
$('dfoff').onclick = function () { if (S.df)
    devil(0); };
$('k3').append($('dfk'));
var decOf = function (a) { return a ? (S.df ? .05 + S.k.adc * .55 : .07) : .05 + S.k.dec * .55; }, glide = function () { return S.df ? .022 * Math.pow(6, ((S.k.sld - .625) * 1.6)) : .022; };
var FONT = {};
'0 3E5149453E 1 00427F4000 2 7249494946 3 2141494D33 4 1814127F10 5 2745454539 6 3C4A494931 7 4121110907 8 3649494936 9 464949291E A 7C1211127C B 7F49494936 C 3E41414122 D 7F4141413E E 7F49494941 F 7F09090901 G 3E41415173 P 7F09090906 # 147F147F14 - 0808080808 + 08083E0808'.split(' ').forEach(function (x, i, a) { if (i % 2)
    FONT[a[i - 1]] = x.match(/../g).map(function (h) { return parseInt(h, 16); }); });
FONT["'"] = [0, 5, 3];
var LCDS = [['#080c10', '#101820', 'rainbow'], ['#b9c49a', '#b0bb91', '#1f2a1c'], ['#120a00', '#1f1300', '#ffa726'], ['#0b2d8f', '#1438a0', '#f2f8ff'], ['#0d0428', '#1b0c3c', '#ffd24a,#ff7f50,#ff4f9a'], ['#020a03', '#081407', '#3dff5a'], ['#0b0e10', '#171b1e', '#8d979e,#ffffff,#8d979e,#ffffff,#8d979e'], ['#070612', '#110f22', '#8f45ff,#6450ff,#4a74ff,#6450ff,#9a45ff,#d05cff']];
var COL, TH = 0;
var inks = function () { return COL[2] == 'rainbow' ? [0, 60, 120, 180, 240, 300, 360].map(function (h) { return "hsl(".concat(h, ",100%,").concat(h == 240 ? 70 : 55, "%)"); }) : COL[2].split(','); };
var HUES = '#ff3b30 #ff6f4d #ff9a1f #ffc81f #f4f03a #a6f02c #2fe05a #1fe0b4 #28c8ff #5a86ff #a46bff #ff55d0 #ff3b30'.split(' '), CODE = [0, '#1f2a1c', '#ff6a3d,#ffa726,#fff07a', '#63d2ff,#b9ecff,#ffffff', '#ffe36a,#ff7f50,#ff4fb4', '#19c9b0,#3dff5a,#e2ff5a', '#7d878e,#ffffff', '#4a8cff,#8f5aff,#ff6cf0'], DIM = '#9fb0bc #4c5a42 #b07020 #a9c4f2 #b08ad0 #2c9a41 #8d979e #8e86c8'.split(' ');
var hue = function (n) { if (!CODE[TH])
    return HUES[n]; var a = CODE[TH].split(','), t = n / 12 * (a.length - 1), i = Math.min(a.length - 2, t | 0), v = function (x, k) { return parseInt(x.slice(k, k + 2), 16); }; return a[1] ? '#' + [1, 3, 5].map(function (k) { return Math.round(v(a[i], k) + (v(a[i + 1], k) - v(a[i], k)) * (t - i)).toString(16).padStart(2, '0'); }).join('') : a[0]; };
function theme(i) { if (!LCDS[i])
    return; TH = i; COL = LCDS[i]; keep('th', i); var a = inks(); if (i == 1)
    a[0] = COL[0]; document.body.style.setProperty('--mix', "linear-gradient(90deg,".concat(a.concat(a[1] ? [] : a).join(), ")")); notes(); }
$('col').onclick = function () { theme((TH + 1) % LCDS.length); if (ws && ws.readyState == 1)
    ws.send('theme ' + TH); };
function paint(c, dots, pal, from, to, tint) {
    if (from === void 0) { from = 0; }
    if (to === void 0) { to = 0; }
    if (tint === void 0) { tint = 0; }
    var g = c.getContext('2d'), a = inks();
    g.fillStyle = COL[1];
    g.fillRect(0, 0, c.width, c.height);
    var ink = a[0];
    if (a[1]) {
        ink = g.createLinearGradient(0, 0, c.width, 0);
        a.forEach(function (x, i) { return ink.addColorStop(i / (a.length - 1), x); });
    }
    if (to) {
        g.fillStyle = pal[tint];
        g.globalAlpha = .3;
        g.fillRect(from * 4, 0, (to - from) * 4, c.height);
        g.globalAlpha = 1;
    }
    g.fillStyle = ink;
    for (var y = 0, old = 0; y < c.ny; y++)
        for (var x = 0; x < c.nx; x++) {
            var v = dots[y * c.nx + x];
            if (v) {
                if (pal && v != old)
                    g.fillStyle = pal[old = v];
                g.fillRect(x * 4, y * 4, 4, 4);
            }
        }
    g.globalAlpha = .4;
    g.fillStyle = COL[0];
    for (var x = 0; x < c.nx; x++)
        g.fillRect(x * 4 + 3, 0, 1, c.height);
    for (var y = 0; y < c.ny; y++)
        g.fillRect(0, y * 4 + 3, c.width, 1);
    g.globalAlpha = 1;
}
var text = function (D, c, x, y, t, v) {
    var e_5, _a;
    if (v === void 0) { v = 1; }
    try {
        for (var t_1 = __values(t), t_1_1 = t_1.next(); !t_1_1.done; t_1_1 = t_1.next()) {
            var ch = t_1_1.value;
            var f = FONT[ch];
            if (f) {
                f.forEach(function (b, i) { for (var k = 0; k < 7; k++)
                    if (b >> k & 1 && x + i >= 0 && x + i < c.nx && y + k < c.ny)
                        D[(y + k) * c.nx + x + i] = v; });
                x += f.length;
            }
            x += 1;
        }
    }
    catch (e_5_1) { e_5 = { error: e_5_1 }; }
    finally {
        try {
            if (t_1_1 && !t_1_1.done && (_a = t_1.return)) _a.call(t_1);
        }
        finally { if (e_5) throw e_5.error; }
    }
};
var root = function (p, i) { for (var k = 0; k < p.len; k++) {
    var j = ((i - k) % p.len + p.len) % p.len;
    if (p.n[j].on != 2)
        return p.n[j].on ? j : -1;
} return -1; }, after = function (p, i) { return p.n[(i + 1) % p.len]; };
var cell = [], line = function (t, c) { var s = el('span', 't', $('seq')); s.textContent = t; return el('div', 'r ' + c, $('seq')); };
{
    var r = line('STEP', '');
    r.id = 'lamps';
    for (var i = 0; i < 16; i++) {
        var d = el('div', '', r);
        cell[i] = { led: el('span', 'led', d) };
        el('span', '', d).textContent = i + 1;
    }
}
el('span', 't', $('seq')).innerHTML = 'NOTE<br>TIE<br>REST';
{
    var g = el('div', 'glass', $('seq'));
    g.id = 'lcdbox';
    el('canvas', '', g).id = 'lcd';
    var r = el('div', 'r', g);
    r.id = 'lanes';
}
var row = function (t, c, f) { var r = line(t, c); for (var i = 0; i < 16; i++)
    f(i, r); };
var _loop_1 = function (i) {
    var d = cell[i].lane = el('div', 'lane', $('lanes'));
    d.tabIndex = 0;
    d.setAttribute('role', 'button');
    var y = null, from = 0, moved = 0;
    var to = function (v) { var s = pat().n[i]; v = Math.min(12, Math.max(0, v)); if (v != s.p || s.on != 1) {
        s.p = v;
        s.on = 1;
        steps();
        save();
    } }, flip = function () { var s = pat().n[i]; s.on = [1, 2, 0][s.on]; steps(); save(); };
    d.onpointerdown = function (e) { e.preventDefault(); d.setPointerCapture(e.pointerId); y = pt(e)[1]; from = pat().n[i].p; moved = 0; };
    d.onpointermove = function (e) { if (y === null)
        return; var m = y - pt(e)[1]; if (Math.abs(m) > 6)
        moved = 1; if (moved)
        to(from + Math.round(m / 9)); };
    d.onpointerup = function () { if (y !== null && !moved)
        flip(); y = null; };
    d.onpointercancel = function () { return y = null; };
    d.onkeydown = function (e) { if (e.key == 'ArrowUp' || e.key == 'ArrowDown') {
        e.preventDefault();
        e.stopPropagation();
        to(pat().n[i].p + (e.key == 'ArrowUp' ? 1 : -1));
    }
    else if (e.key == 'Enter') {
        e.preventDefault();
        flip();
    } };
};
for (var i = 0; i < 16; i++) {
    _loop_1(i);
}
var knob = function (i, r, f, n) {
    if (n === void 0) { n = 1; }
    var b = el('button', 'key', r), k = el('span', 'f', b);
    b.l = Array.from({ length: n }, function () { return el('span', 'led', k); });
    b.onclick = function () { f(pat().n[i]); steps(); save(); };
    return b;
};
row('OCT −+', 'oct two', function (i, r) { return cell[i].o = knob(i, r, function (s) { return s.o = s.o == 0 ? 1 : s.o == 1 ? -1 : 0; }, 2); });
row('ACCENT', 'acc', function (i, r) { return cell[i].a = knob(i, r, function (s) { return s.a ^= 1; }); });
row('SLIDE', 'sld', function (i, r) { return cell[i].s = knob(i, r, function (s) { return s.s ^= 1; }); });
var at = -1;
function steps() {
    var p = pat();
    cell.forEach(function (c, i) {
        var s = p.n[i], x = i >= p.len;
        c.lane.setAttribute('aria-label', "Step ".concat(i + 1, ": ") + (s.on == 2 ? 'tie' : s.on ? NN[s.p] : 'rest'));
        c.lane.setAttribute('aria-pressed', !!s.on);
        c.led.parentNode.classList.toggle('x', x);
        var on = function (b, v, l) { b.classList.toggle('x', x); v.forEach(function (q, k) { return b.l[k].classList.toggle('on', !!q); }); lit(b, v); b.setAttribute('aria-label', "Step ".concat(i + 1, " ").concat(l)); b.setAttribute('aria-pressed', v.some(function (q) { return q; })); };
        on(c.o, [s.o < 0, s.o > 0], 'octave ' + (s.o > 0 ? 'up' : s.o < 0 ? 'down' : 'normal'));
        on(c.a, [s.a], 'accent');
        on(c.s, [s.s], 'slide');
    });
    $('len').textContent = p.len;
    __spreadArray([], __read($('pats').children), false).forEach(function (b, i) { b.setAttribute('aria-pressed', i == S.pat); b.querySelector('.led').classList.toggle('on', i == S.pat); lit(b, [i == S.pat]); });
    notes();
}
function lit(b, v) { var f = b.querySelector('.f'); if (f) {
    f.classList.toggle('lit', v.some(function (q) { return q; }));
    f.classList.toggle('lo', v.length > 1 && !!v[0]);
} }
function notes() {
    var c = $('lcd'), p = pat(), w = c.nx, h = c.ny;
    if (!w || h < 12)
        return;
    var D = new Uint8Array(w * h), X = function (i) { return Math.round(i * w / 16); }, Y = function (s) { return h - 11 - Math.round((h - 12) * s.p / 12 * (h - 11) / (h - 12)); }, set = function (x, y, v) {
        if (v === void 0) { v = 1; }
        if (x >= 0 && x < w && y >= 0 && y < h)
            D[y * w + x] = v;
    };
    var tint = 1;
    for (var i = 0; i < 16; i++) {
        var me = p.n[i], q = i < p.len ? root(p, i) : -1, s = q < 0 ? me : p.n[q], tie = me.on == 2 && i > 0, more = i < p.len - 1 && after(p, i).on == 2, a = X(i) + (tie ? -2 : 2), b = X(i + 1) - 2, y = Math.max(0, Y(s)), ink = q < 0 ? 1 : 2 + s.p;
        if (i == at)
            tint = ink;
        if (i && i % 4 == 0)
            for (var k = 0; k < h; k += 2)
                set(X(i), k);
        if (i >= p.len) {
            for (var k = h - 6; k < h - 4; k++)
                set((a + b) / 2 | 0, k);
            continue;
        }
        if (q < 0) {
            for (var x = a + 4; x < b - 3; x++)
                set(x, h - 6);
            continue;
        }
        for (var x = a; x < b; x++)
            for (var k = 0; k < 11; k++)
                if (s.a || k == 0 || k == 10 || (x == a && !tie) || (x == b - 1 && !more))
                    set(x, y + k, ink);
        var t = me.on == 2 ? '-' : NN[s.p], tw = t.length * 6 - 1 - (t[1] == "'" ? 2 : 0);
        text(D, c, Math.round((a + b - tw) / 2), y + 2, t, s.a ? 0 : ink);
        var n = after(p, i);
        if (me.s && n.on == 1) {
            var y2 = Math.max(0, Y(n)) + 5, y1 = y + 5, m = Math.max(4, Math.abs(y2 - y1));
            for (var k = 0; k <= m; k++) {
                var x = b + Math.round(4 * k / m), q_1 = Math.round(y1 + (y2 - y1) * k / m);
                set(x, q_1, ink);
                set(x, q_1 + 1, ink);
            }
        }
    }
    var go = at >= 0 && at < p.len;
    paint(c, D, __spreadArray([0, DIM[TH]], __read(NN.map(function (_, n) { return hue(n); })), false), go ? X(at) : 0, go ? X(at + 1) : 0, tint);
}
var _loop_2 = function (i) {
    var b = el('button', 'key', $('pats'));
    b.append('P' + (i + 1));
    el('span', 'led', el('span', 'f', b));
    b.setAttribute('aria-label', 'Pattern ' + (i + 1));
    b.onclick = function () { S.pat = i; steps(); save(); };
};
for (var i = 0; i < 16; i++) {
    _loop_2(i);
}
$('less').onclick = function () { pat().len = Math.max(1, pat().len - 1); steps(); save(); };
$('more').onclick = function () { pat().len = Math.min(16, pat().len + 1); steps(); save(); };
var undo = null;
var change = function (b, t, f) { return b.onclick = function () {
    if (undo && undo.b == b && undo.i == S.pat) {
        S.p[undo.i] = undo.p;
        undo = null;
        b.firstChild.textContent = t;
        steps();
        save();
        return;
    }
    if (undo)
        undo.b.firstChild.textContent = undo.t;
    undo = { b: b, t: t, i: S.pat, p: JSON.parse(JSON.stringify(pat())) };
    f();
    b.firstChild.textContent = 'UNDO';
    var u = undo;
    setTimeout(function () { if (undo == u) {
        undo = null;
        b.firstChild.textContent = t;
    } }, 4000);
    steps();
    save();
}; };
change($('clr'), 'CLEAR', function () { return S.p[S.pat] = __assign(__assign({}, read('')), { len: pat().len }); });
change($('new'), 'NEW RIFF', function () { var sc = [0, 0, 0, 0, 3, 5, 7, 10, 12, 1], r = function (n) { return Math.random() < n; }; S.p[S.pat] = { len: pat().len, n: Array.from({ length: 16 }, function (_, i) { return ({ on: i == 0 || r(.7) ? 1 : r(.35) ? 2 : 0, p: i ? sc[Math.random() * sc.length | 0] : 0, o: r(.2) ? 1 : r(.12) ? -1 : 0, a: r(.28) ? 1 : 0, s: r(.25) ? 1 : 0 }); }) }; });
var ac, osc, f1, f2, amp, master, sh, shG = 0, timer = 0, next = 0, pos = 0, tied = null, marks = [], env = { t: -9, acc: 0 }, hz = 65.4;
var cents = function () { return S.k.cut * 6000; }, semi = function () { return Math.round(S.k.tune * 24 - 12); }, freq = function (n) { return 440 * Math.pow(2, ((n - 69) / 12)); };
function wire() {
    ac = new (window.AudioContext || webkitAudioContext)();
    osc = ac.createOscillator();
    f1 = ac.createBiquadFilter();
    f2 = ac.createBiquadFilter();
    amp = ac.createGain();
    master = ac.createGain();
    sh = ac.createWaveShaper();
    f1.type = f2.type = 'lowpass';
    f1.frequency.value = f2.frequency.value = 90;
    amp.gain.value = 0;
    osc.connect(f1);
    f1.connect(f2);
    f2.connect(amp);
    amp.connect(sh);
    sh.connect(master);
    master.connect(ac.destination);
    osc.start();
    live();
}
function live() {
    var e_6, _a;
    if (!ac)
        return;
    var t = ac.currentTime, g = S.df ? 1.6 + S.k.drv * 10 : 1.6;
    if (g != shG) {
        shG = g;
        var c = new Float32Array(1025);
        for (var i = 0; i < 1025; i++)
            c[i] = Math.tanh((i / 512 - 1) * g) * Math.tanh(1.6) / Math.tanh(g);
        sh.curve = c;
    }
    osc.type = S.w ? 'square' : 'sawtooth';
    try {
        for (var _b = __values([f1, f2]), _c = _b.next(); !_c.done; _c = _b.next()) {
            var f = _c.value;
            f.detune.setTargetAtTime(cents(), t, .01);
        }
    }
    catch (e_6_1) { e_6 = { error: e_6_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_6) throw e_6.error; }
    }
    f1.Q.setTargetAtTime(S.k.res * 19, t, .01);
    f2.Q.setTargetAtTime(S.k.res * 5 - 1, t, .01);
    master.gain.setTargetAtTime(S.out ? 0 : S.k.vol * .5, t, .01);
}
function play(i, t, d) {
    var e_7, _a;
    var p = pat(), s = p.n[i], n = LOW + s.p + 12 * s.o + semi(), hold = s.s || after(p, i).on == 2 && p.len > 1;
    marks.push({ t: t, i: i, n: s.on == 1 ? n : null, a: s.a, tie: tied !== null });
    var end = function (n) { if (hold)
        tied = n;
    else {
        tied = null;
        amp.gain.setTargetAtTime(0, t + d * .55, .008);
        midi(t + d * .55, function () { return off(n); });
    } };
    if (s.on == 2 && tied !== null)
        return end(tied);
    if (s.on != 1) {
        if (tied !== null) {
            amp.gain.setTargetAtTime(0, t, .006);
            midi(t, function () { return off(); });
        }
        tied = null;
        return;
    }
    if (tied !== null)
        osc.frequency.setTargetAtTime(freq(n), t, glide());
    else {
        osc.frequency.setValueAtTime(freq(n), t);
        var tr = S.df ? Math.pow(2, ((n - 48) / 12 * S.k.trk * 2)) : 1, top = 90 * tr * Math.pow(2, (S.k.env * 4.5 * (s.a ? 1 + .5 * S.k.acc : 1))), dec = decOf(s.a);
        try {
            for (var _b = __values([f1, f2]), _c = _b.next(); !_c.done; _c = _b.next()) {
                var f = _c.value;
                f.frequency.setValueAtTime(Math.min(top, 9000), t);
                f.frequency.setTargetAtTime(90 * tr, t + .003, dec);
            }
        }
        catch (e_7_1) { e_7 = { error: e_7_1 }; }
        finally {
            try {
                if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
            }
            finally { if (e_7) throw e_7.error; }
        }
    }
    amp.gain.setTargetAtTime((s.a ? .42 + .45 * S.k.acc : .42), t, S.df && !s.a ? .002 + S.k.atk * .012 : .002);
    midi(t, function () { return note(n, s.a ? 90 + Math.round(37 * S.k.acc) : 84); });
    end(n);
}
var gap = 1e9, busy = 0;
var look = function () { return gap = Math.min(gap, performance.now() - ac.currentTime * 1000); };
var run = function () { look(); knobs(); while (next < ac.currentTime + .12) {
    var d = 15 / bpm(S.k.bpm);
    if (pos >= pat().len)
        pos = 0;
    play(pos, next, d);
    next += d;
    pos++;
} };
var runs = function (v) { $('play').setAttribute('aria-pressed', !!v); $('play').querySelector('.led').classList.toggle('on', !!v); lit($('play'), [!!v]); }, lamp = function (i) { at = i; cell.forEach(function (x, k) { x.led.classList.toggle('on', k == i); x.led.parentNode.classList.toggle('now', k == i); }); notes(); };
function start() {
    return __awaiter(this, void 0, void 0, function () {
        var c, i;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    if (S.out && up) {
                        if (timer)
                            return [2];
                        for (c in sent)
                            delete sent[c];
                        held = null;
                        sentLine = '';
                        timer = setInterval(knobs, 25);
                        knobs();
                        toPanel();
                        ws.send('bplay');
                        runs(1);
                        return [2];
                    }
                    if (busy)
                        return [2];
                    busy = 1;
                    if (!ac)
                        wire();
                    return [4, ac.resume()];
                case 1:
                    _a.sent();
                    gap = 1e9;
                    i = 0;
                    _a.label = 2;
                case 2:
                    if (!(i < 12)) return [3, 5];
                    look();
                    return [4, new Promise(function (r) { return setTimeout(r, 5); })];
                case 3:
                    _a.sent();
                    _a.label = 4;
                case 4:
                    i++;
                    return [3, 2];
                case 5:
                    busy = 0;
                    if (document.hidden)
                        return [2];
                    live();
                    pos = 0;
                    tied = null;
                    marks = [];
                    next = ac.currentTime + .06;
                    timer = setInterval(run, 25);
                    run();
                    runs(1);
                    return [2];
            }
        });
    });
}
function stop() {
    var e_8, _a;
    clearInterval(timer);
    timer = 0;
    jobs.forEach(clearTimeout);
    jobs.clear();
    if (S.out && up)
        ws.send('bstop');
    for (var c in sent)
        delete sent[c];
    held = null;
    if (ac) {
        amp.gain.cancelScheduledValues(0);
        amp.gain.setTargetAtTime(0, ac.currentTime, .01);
        try {
            for (var _b = __values([f1, f2, osc]), _c = _b.next(); !_c.done; _c = _b.next()) {
                var f = _c.value;
                f.frequency.cancelScheduledValues(0);
            }
        }
        catch (e_8_1) { e_8 = { error: e_8_1 }; }
        finally {
            try {
                if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
            }
            finally { if (e_8) throw e_8.error; }
        }
    }
    marks = [];
    lamp(-1);
    runs(0);
}
$('play').onclick = function () { return timer ? stop() : start(); };
addEventListener('keydown', function (e) { if (e.key == ' ' && e.target.tagName != 'BUTTON') {
    e.preventDefault();
    $('play').click();
} });
document.addEventListener('visibilitychange', function () { if (document.hidden && timer && !S.out)
    stop(); });
var ws, up = 0, held = null;
var jobs = new Set(), tx = function (a, b, c) { if (ws && ws.readyState == 1)
    ws.send(new Uint8Array([a | Math.max(0, Math.min(15, +(keep('ch') || 0))), b, c])); };
var midi = function (t, f) { if (!S.out)
    return; var j = setTimeout(function () { jobs.delete(j); f(); }, Math.max(0, t * 1000 + gap - performance.now())); jobs.add(j); };
var CC = [[74, 'cut'], [71, 'res'], [12, 'env'], [75, 'dec']], sent = {};
function riff() {
    var p = pat(), o = [];
    for (var i = 0; i < p.len; i++) {
        var s = p.n[i], h = s.s || after(p, i).on == 2 && p.len > 1 ? 1 : 0;
        o.push(s.on == 2 ? 't' + h : s.on == 1 ? (LOW + s.p + 12 * s.o + semi()) + ',' + (s.a ? 90 + Math.round(37 * S.k.acc) : 84) + ',' + h + (S.df ? ',' + Math.round(S.k[s.a ? 'adc' : 'dec'] * 127) : '') : 'r');
    }
    return 'bass ' + Math.round(bpm(S.k.bpm) * 10) + ' ' + Math.max(0, Math.min(15, +(keep('ch') || 0))) + ' ' + p.len + ' ' + o.join(' ');
}
var sentLine = '';
function toPanel() { try {
    if (!S.out || !timer || !up)
        return;
    var l = riff();
    if (l != sentLine) {
        sentLine = l;
        ws.send(l);
    }
}
catch (e) { } }
function heard(k) { if (!S.out || !timer)
    return; var p = pat(), i = k % p.len, s = p.n[i]; lamp(i); if (s.on == 1) {
    hz = freq(LOW + s.p + 12 * s.o + semi());
    env = { t: performance.now() / 1000, acc: s.a };
} }
function panelRuns(on) { if (on && !timer && !busy && up) {
    if (!S.out) {
        S.out = 1;
        outs();
        live();
    }
    sentLine = riff();
    timer = setInterval(knobs, 25);
    runs(1);
}
else if (!on && timer && S.out) {
    clearInterval(timer);
    timer = 0;
    for (var c in sent)
        delete sent[c];
    lamp(-1);
    runs(0);
} }
function knobs() {
    var e_9, _a;
    if (S.out && timer)
        try {
            for (var CC_1 = __values(CC), CC_1_1 = CC_1.next(); !CC_1_1.done; CC_1_1 = CC_1.next()) {
                var _b = __read(CC_1_1.value, 2), c = _b[0], k = _b[1];
                if (c == 75 && S.df)
                    continue;
                var v = Math.round(S.k[k] * 127);
                if (sent[c] !== v)
                    tx(0xB0, c, sent[c] = v);
            }
        }
        catch (e_9_1) { e_9 = { error: e_9_1 }; }
        finally {
            try {
                if (CC_1_1 && !CC_1_1.done && (_a = CC_1.return)) _a.call(CC_1);
            }
            finally { if (e_9) throw e_9.error; }
        }
}
function rest() { off(); tx(0xB0, 65, 0); tx(0xB0, 121, 0); for (var c in sent)
    delete sent[c]; }
function note(n, v) { var old = held; if (old === n)
    return; held = n; tx(0xB0, 65, old === null ? 0 : 127); tx(0x90, n, v); if (old !== null)
    tx(0x80, old, 0); }
function off(n) { if (held !== null && (n === undefined || n === held)) {
    tx(0x80, held, 0);
    held = null;
} }
var outs = function () { $('out').setAttribute('aria-pressed', !!S.out); $('out').querySelector('.led').classList.toggle('on', !!S.out); $('out').disabled = !up && !S.out; $('snd').disabled = !up; };
$('out').onclick = function () { if (!S.out && !up)
    return; if (timer)
    stop(); if (S.out) {
    jobs.forEach(clearTimeout);
    jobs.clear();
    rest();
} S.out ^= 1; outs(); live(); save(); if (S.out && S.df)
    dfProg(); };
(function go() { if (!/^http/.test(location.protocol))
    return; $('back').hidden = 0; try {
    ws = new WebSocket('ws://' + location.hostname + ':81/');
    ws.binaryType = 'arraybuffer';
    ws.onopen = function () { up = 1; outs(); ws.send('303'); };
    ws.onmessage = function (e) { var d = e.data; if (typeof d != 'string')
        return; if (d.startsWith('theme '))
        theme(+d.slice(6));
    else if (d.startsWith('bstep '))
        heard(+d.slice(6));
    else if (d.startsWith('brun '))
        panelRuns(d[5] == '1'); };
    ws.onclose = function () { up = 0; if (timer && S.out) {
        clearInterval(timer);
        timer = 0;
        lamp(-1);
        runs(0);
    } held = null; for (var c in sent)
        delete sent[c]; if (S.out) {
        S.out = 0;
        live();
    } outs(); setTimeout(go, 2000); };
}
catch (e) { } })();
var AK = '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.', two = function (v) { return [v & 127, v >> 7]; }, sx = function (op) {
    var a = [];
    for (var _i = 1; _i < arguments.length; _i++) {
        a[_i - 1] = arguments[_i];
    }
    return __spreadArray(__spreadArray([0xF0, 0x47, 0, op, 0x48], __read(a), false), [0xF7], false);
}, NEED = [[0x48, 1], [0x6E, 40], [0x70, 0]];
var peek = function (i, at) { return sx.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([0x27], __read(two(i)), false), [0], false), __read(two(at)), false), [1, 0], false)); }, poke = function (i, at, v) { return sx.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([0x28], __read(two(i)), false), [0], false), __read(two(at)), false), [1, 0, v & 15, v >> 4], false)); }, was = {};
function ask(ms) {
    return __awaiter(this, void 0, void 0, function () {
        var out, _loop_4, i;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    out = [];
                    _loop_4 = function (i) {
                        var q, c, t, a, x, e_10, m;
                        return __generator(this, function (_b) {
                            switch (_b.label) {
                                case 0:
                                    q = ms.slice(i, i + 24), c = new AbortController(), t = setTimeout(function () { return c.abort(); }, 15000);
                                    a = void 0, x = void 0;
                                    _b.label = 1;
                                case 1:
                                    _b.trys.push([1, 4, 5, 6]);
                                    return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: q.flat().map(function (b) { return b.toString(16).padStart(2, 0); }).join(''), signal: c.signal })];
                                case 2:
                                    a = _b.sent();
                                    return [4, a.text()];
                                case 3:
                                    x = _b.sent();
                                    return [3, 6];
                                case 4:
                                    e_10 = _b.sent();
                                    throw Error('The panel does not answer.');
                                case 5:
                                    clearTimeout(t);
                                    return [7];
                                case 6:
                                    if (!a.ok)
                                        throw Error(x);
                                    m = (x.match(/f0.*?f7/gi) || []).map(function (y) { return y.match(/../g).map(function (b) { return parseInt(b, 16); }); });
                                    if (m.length != q.length)
                                        throw Error('An answer is missing.');
                                    out.push.apply(out, __spreadArray([], __read(m), false));
                                    return [2];
                            }
                        });
                    };
                    i = 0;
                    _a.label = 1;
                case 1:
                    if (!(i < ms.length)) return [3, 4];
                    return [5, _loop_4(i)];
                case 2:
                    _a.sent();
                    _a.label = 3;
                case 3:
                    i += 24;
                    return [3, 1];
                case 4:
                    if (out.some(function (m) { return m[3] == 0x16 && m[5]; }))
                        throw Error('The S2000 said no.');
                    return [2, out];
            }
        });
    });
}
var bytes = function (ms) { return __awaiter(void 0, void 0, void 0, function () { return __generator(this, function (_a) {
    switch (_a.label) {
        case 0: return [4, ask(ms)];
        case 1: return [2, (_a.sent()).map(function (m) { if (m.length != 15)
                throw Error('The answer was cut short.'); return m[12] | m[13] << 4; })];
    }
}); }); }, tell = function (t, bad) { $('say').textContent = t; $('say').className = bad ? 'bad' : ''; };
var opened = 0;
function sounds() {
    return __awaiter(this, void 0, void 0, function () {
        var me, m_1, n, names, b_1, e_11;
        var _this = this;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    if (timer)
                        stop();
                    me = ++opened;
                    $('box').hidden = 0;
                    $('list').replaceChildren();
                    tell('Asking the S2000...');
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 4, , 5]);
                    return [4, ask([sx(2)])];
                case 2:
                    m_1 = (_a.sent())[0], n = m_1[5] | m_1[6] << 7, names = Array.from({ length: n }, function (_, k) { return m_1.slice(7 + 12 * k, 19 + 12 * k).map(function (c) { return AK[c] || ' '; }).join('').trim(); });
                    if (!n)
                        throw Error('No programs in memory yet. Load a sound first.');
                    return [4, bytes(names.flatMap(function (_, i) { return [peek(i, 15), peek(i, 0x48)]; }))];
                case 3:
                    b_1 = _a.sent();
                    if (me != opened)
                        return [2];
                    names.forEach(function (t, i) {
                        var k = el('button', '', $('list')), l = el('span', 'led', k), id = i + ' ' + t;
                        el('span', '', k).textContent = b_1[2 * i] + 1 + '  ' + t;
                        var e = el('em', '', k), lit = function (v) { l.classList.toggle('on', !!v); e.textContent = v ? was[id] ? 'UNDO' : 'SLIDE' : ''; k.setAttribute('aria-pressed', !!v); };
                        lit(b_1[2 * i + 1]);
                        k.onclick = function () { return __awaiter(_this, void 0, void 0, function () {
                            var all, old, now, to_1, x_1;
                            return __generator(this, function (_a) {
                                switch (_a.label) {
                                    case 0:
                                        all = __spreadArray([], __read($('list').children), false);
                                        all.forEach(function (x) { return x.disabled = 1; });
                                        _a.label = 1;
                                    case 1:
                                        _a.trys.push([1, 5, , 6]);
                                        old = was[id];
                                        return [4, bytes(NEED.map(function (_a) {
                                                var _b = __read(_a, 1), a = _b[0];
                                                return peek(i, a);
                                            }))];
                                    case 2:
                                        now = _a.sent(), to_1 = old || NEED.map(function (x) { return x[1]; });
                                        return [4, ask(NEED.map(function (_a, j) {
                                                var _b = __read(_a, 1), a = _b[0];
                                                return poke(i, a, to_1[j]);
                                            }))];
                                    case 3:
                                        _a.sent();
                                        return [4, bytes(NEED.map(function (_a) {
                                                var _b = __read(_a, 1), a = _b[0];
                                                return peek(i, a);
                                            }))];
                                    case 4:
                                        if ((_a.sent()) + '' != to_1 + '')
                                            throw Error('The S2000 did not take it.');
                                        if (old)
                                            delete was[id];
                                        else if (now + '' != to_1 + '')
                                            was[id] = now;
                                        lit(to_1[0]);
                                        tell(old ? t + ' is back to how it was.' : t + ' slides now. Select it on the S2000 and turn S2000 OUT on. To keep it, save it on the S2000.');
                                        return [3, 6];
                                    case 5:
                                        x_1 = _a.sent();
                                        tell(x_1.message, 1);
                                        return [3, 6];
                                    case 6:
                                        all.forEach(function (x) { return x.disabled = 0; });
                                        return [2];
                                }
                            });
                        }); };
                    });
                    tell('Tap a program to make it slide like a 303: one note at a time, with glide.');
                    return [3, 5];
                case 4:
                    e_11 = _a.sent();
                    if (me == opened)
                        tell(e_11.message, 1);
                    return [3, 5];
                case 5: return [2];
            }
        });
    });
}
var picking = 0;
function pick() {
    return __awaiter(this, void 0, void 0, function () {
        var want, m, n, i_1, k, _a, no, have, e_12;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    if (!S.out || !up || picking)
                        return [2];
                    picking = 1;
                    want = S.w ? 'RS SQUARE' : 'RS SAW';
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 6, , 7]);
                    return [4, ask([sx(2)])];
                case 2:
                    m = (_b.sent())[0], n = m[5] | m[6] << 7;
                    i_1 = -1;
                    for (k = 0; k < n && i_1 < 0; k++)
                        if (m.slice(7 + 12 * k, 19 + 12 * k).map(function (c) { return AK[c] || ' '; }).join('').trim() == want)
                            i_1 = k;
                    if (i_1 < 0)
                        throw Error(want + ' is not in the S2000. It comes from the Rosetta stick at power-on.');
                    return [4, bytes(__spreadArray([peek(i_1, 15)], __read(NEED.map(function (_a) {
                            var _b = __read(_a, 1), a = _b[0];
                            return peek(i_1, a);
                        })), false))];
                case 3:
                    _a = __read.apply(void 0, [_b.sent()]), no = _a[0], have = _a.slice(1);
                    if (!(have + '' != NEED.map(function (x) { return x[1]; }) + '')) return [3, 5];
                    return [4, ask(NEED.map(function (_a) {
                            var _b = __read(_a, 2), a = _b[0], v = _b[1];
                            return poke(i_1, a, v);
                        }))];
                case 4:
                    _b.sent();
                    _b.label = 5;
                case 5:
                    off();
                    tx(0xC0, no, 0);
                    if (S.df)
                        setTimeout(dfProg, 0);
                    return [3, 7];
                case 6:
                    e_12 = _b.sent();
                    $('box').hidden = 0;
                    $('list').replaceChildren();
                    tell(e_12.message, 1);
                    return [3, 7];
                case 7:
                    picking = 0;
                    return [2];
            }
        });
    });
}
var kpeek = function (i, g, at) { return sx.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([0x29], __read(two(i)), false), [g], false), __read(two(at)), false), [1, 0], false)); }, kpoke = function (i, g, at, v) { return sx.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([0x2A], __read(two(i)), false), [g], false), __read(two(at)), false), [1, 0, v & 15, v >> 4], false)); }, dfWas = {};
var dfBusy = 0, dfAgain = 0;
function dfProg() {
    return __awaiter(this, void 0, void 0, function () {
        var _loop_5, e_13;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    if (!S.out || !up)
                        return [2];
                    if (dfBusy) {
                        dfAgain = 1;
                        return [2];
                    }
                    dfBusy = 1;
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 6, , 7]);
                    _loop_5 = function () {
                        var _loop_6, _b, _c, _d, _i, id_1, want, m, n, i, k, id, _e, g, r, b_2, _f;
                        return __generator(this, function (_g) {
                            switch (_g.label) {
                                case 0:
                                    dfAgain = 0;
                                    if (!!S.df) return [3, 5];
                                    _loop_6 = function (id_1) {
                                        var w;
                                        return __generator(this, function (_h) {
                                            switch (_h.label) {
                                                case 0:
                                                    w = dfWas[id_1];
                                                    return [4, ask(__spreadArray([poke(w.i, 0x6E, w.r)], __read(w.o.flatMap(function (v, g) { return [kpoke(w.i, g, 8, v[0]), kpoke(w.i, g, 12, v[1])]; })), false))];
                                                case 1:
                                                    _h.sent();
                                                    delete dfWas[id_1];
                                                    return [2];
                                            }
                                        });
                                    };
                                    _b = dfWas;
                                    _c = [];
                                    for (_d in _b)
                                        _c.push(_d);
                                    _i = 0;
                                    _g.label = 1;
                                case 1:
                                    if (!(_i < _c.length)) return [3, 4];
                                    _d = _c[_i];
                                    if (!(_d in _b)) return [3, 3];
                                    id_1 = _d;
                                    return [5, _loop_6(id_1)];
                                case 2:
                                    _g.sent();
                                    _g.label = 3;
                                case 3:
                                    _i++;
                                    return [3, 1];
                                case 4: return [2, "continue"];
                                case 5:
                                    want = S.w ? 'RS SQUARE' : 'RS SAW';
                                    return [4, ask([sx(2)])];
                                case 6:
                                    m = (_g.sent())[0], n = m[5] | m[6] << 7;
                                    i = -1;
                                    for (k = 0; k < n && i < 0; k++)
                                        if (m.slice(7 + 12 * k, 19 + 12 * k).map(function (c) { return AK[c] || ' '; }).join('').trim() == want)
                                            i = k;
                                    if (i < 0)
                                        throw Error(want + ' is not in the S2000. It comes from the Rosetta stick at power-on.');
                                    id = i + ' ' + want;
                                    if (!!dfWas[id]) return [3, 11];
                                    return [4, bytes([peek(i, 0x2A), peek(i, 0x6E)])];
                                case 7:
                                    _e = __read.apply(void 0, [_g.sent(), 2]), g = _e[0], r = _e[1];
                                    if (!g) return [3, 9];
                                    return [4, bytes(Array.from({ length: g }, function (_, k) { return [kpeek(i, k, 8), kpeek(i, k, 12)]; }).flat())];
                                case 8:
                                    _f = _g.sent();
                                    return [3, 10];
                                case 9:
                                    _f = [];
                                    _g.label = 10;
                                case 10:
                                    b_2 = _f;
                                    dfWas[id] = { i: i, r: r, o: Array.from({ length: g }, function (_, k) { return [b_2[2 * k], b_2[2 * k + 1]]; }) };
                                    _g.label = 11;
                                case 11: return [4, ask(__spreadArray([poke(i, 0x6E, Math.round(90 - S.k.sld * 80))], __read(dfWas[id].o.flatMap(function (_, g) { return [kpoke(i, g, 8, Math.round(S.k.trk * 24)), kpoke(i, g, 12, Math.round(S.k.atk * 15))]; })), false))];
                                case 12:
                                    _g.sent();
                                    return [2];
                            }
                        });
                    };
                    _a.label = 2;
                case 2: return [5, _loop_5()];
                case 3:
                    _a.sent();
                    _a.label = 4;
                case 4:
                    if (dfAgain) return [3, 2];
                    _a.label = 5;
                case 5: return [3, 7];
                case 6:
                    e_13 = _a.sent();
                    $('box').hidden = 0;
                    $('list').replaceChildren();
                    tell(e_13.message, 1);
                    return [3, 7];
                case 7:
                    dfBusy = 0;
                    return [2];
            }
        });
    });
}
$('snd').onclick = sounds;
$('shut').onclick = function () { opened++; $('box').hidden = 1; };
addEventListener('keydown', function (e) { if (e.key == 'Escape') {
    $('shut').click();
    drawer(false);
} });
if (S.out)
    S.out = 0;
var buf = new Float32Array(960);
function wave(open) {
    var N = 160, ratio = Math.min(70, 90 * Math.pow(2, (cents() / 1200)) * open / hz), w = 2 * Math.PI * ratio / N, y = [];
    var lp = function (db) { var q = Math.pow(10, (db / 20)), a = Math.sin(w) / (2 * q), c = Math.cos(w), n = 1 + a; return [(1 - c) / 2 / n, (1 - c) / n, -2 * c / n, (1 - a) / n, 0, 0, 0, 0]; }, A = lp(S.k.res * 19), B = lp(S.k.res * 5 - 1);
    var go = function (f, x) { var o = f[0] * x + f[1] * f[4] + f[0] * f[5] - f[2] * f[6] - f[3] * f[7]; f[5] = f[4]; f[4] = x; f[7] = f[6]; f[6] = o; return o; };
    for (var i = 0; i < 960; i++) {
        var p = i % N / N;
        buf[i] = go(B, go(A, S.w ? (p < .5 ? .8 : -.8) : 1 - 2 * p));
    }
    return buf;
}
var drawn = '', drawnAt = 0;
function draw() {
    requestAnimationFrame(draw);
    var c = $('scope'), W = c.nx, H = c.ny;
    if (!W)
        return;
    if (timer) {
        var t = performance.now();
        if (SLOW && t - drawnAt < 60)
            return;
        drawnAt = t;
        drawn = '';
    }
    else {
        var k = [W, H, S.pat, S.w, JSON.stringify(S.k), hz, env.t, env.acc, inks(), COL[1], c.width].join();
        if (k == drawn)
            return;
        drawn = k;
    }
    var now = S.out && timer ? performance.now() / 1000 : ac ? ac.currentTime : 0;
    while (marks.length && marks[0].t <= now && timer) {
        var m = marks.shift();
        lamp(m.i);
        if (m.n !== null) {
            hz = freq(m.n);
            if (!m.tie)
                env = { t: m.t, acc: m.a };
        }
    }
    var e = timer ? Math.exp(-(now - env.t) / (decOf(env.acc))) : .35, b = wave(1 + (Math.pow(2, (S.k.env * 4.5 * (env.acc ? 1 + .5 * S.k.acc : 1))) - 1) * Math.max(0, Math.min(1, e)));
    var D = new Uint8Array(W * H);
    text(D, c, 1, 1, 'P' + (S.pat + 1));
    var q = '' + bpm(S.k.bpm);
    text(D, c, W - q.length * 6, 1, q);
    for (var x = 0; x < W; x++) {
        var a = 1e9, z = -1;
        for (var k = Math.floor(x * 320 / W); k <= Math.ceil((x + 1) * 320 / W); k++) {
            var y = Math.min(H - 2, Math.max(10, Math.round(10 + (H - 12) * (.5 - Math.tanh(b[Math.min(959, 600 + k)] * .7) * .5))));
            a = Math.min(a, y);
            z = Math.max(z, y);
        }
        for (var k = a; k <= z; k++)
            D[k * W + x] = 1;
    }
    paint(c, D);
}
var _loop_3 = function (t) {
    document.addEventListener(t, function (e) { if (t != 'touchmove' || !$('list').contains(e.target))
        e.preventDefault(); }, { passive: false });
};
try {
    for (var _b = __values(['gesturestart', 'contextmenu', 'touchmove']), _c = _b.next(); !_c.done; _c = _b.next()) {
        var t = _c.value;
        _loop_3(t);
    }
}
catch (e_1_1) { e_1 = { error: e_1_1 }; }
finally {
    try {
        if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
    }
    finally { if (e_1) throw e_1.error; }
}
addEventListener('resize', size);
COL = LCDS[0];
waves();
outs();
lampDF();
size();
theme(+(keep('th') || 0));
draw();
</script><script src=/rs.js></script></html>
)W303";
static const char WEB_DRUMS[] PROGMEM = R"WDRUM(<!doctype html><html lang=en><meta charset=utf-8><script>window.__TA=["body","button",".lcd b",".ln",".s"];window.__GF=[[".st","",[1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1],4]];(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#17181a">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000 drums</title>
<style>*{box-sizing:border-box;-webkit-user-select:none;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;-webkit-tap-highlight-color:transparent}
body{margin:0;height:100vh;overflow:hidden;background:#0d0d0e;color:#c9ccd1;font:700 10px/1 "Helvetica Neue Condensed","Arial Narrow","Roboto Condensed",Arial,sans-serif;letter-spacing:.4px;touch-action:none;overscroll-behavior:none}
#rig{position:fixed;left:0;top:0;-webkit-transform-origin:0 0;transform-origin:0 0;display:flex;flex-direction:column;gap:6px;padding:0 10px 8px 10px;padding:0 max(10px,env(safe-area-inset-right)) max(8px,env(safe-area-inset-bottom)) max(10px,env(safe-area-inset-left));background:radial-gradient(120% 90% at 50% 0,#2a2c30,#1b1c1f 70%)}
#rig.rot{-webkit-transform:rotate(90deg) translateY(-100%);transform:rotate(90deg) translateY(-100%)}
button{font:inherit;color:inherit;letter-spacing:inherit;border:0;background:none;padding:0;cursor:pointer;touch-action:none}
:focus-visible{outline:2px solid #ffb547;outline-offset:1px}
[hidden]{display:none!important}
#top{flex:none;height:28px;display:flex;align-items:center;gap:8px;margin:0 -60px;padding:0 70px;background:#0f1011;box-shadow:0 1px 0 rgba(255,255,255,0.078);white-space:nowrap}
#top b{font-size:13px;letter-spacing:1.6px;background:linear-gradient(90deg,#ff5f45,#ffb547,#ffe25a,#6fe08a,#4cc3ff,#b27cff);-webkit-background-clip:text;-webkit-background-clip:text;background-clip:text;color:rgba(0,0,0,0)}
#top i{font:italic 700 13px Georgia,"Times New Roman",serif;color:#e6e8eb;margin-right:auto}
#top a,#top>button{color:#e4e6e8;background:#222427;text-decoration:none;font-size:9px;letter-spacing:1px;border:1px solid #5d6064;padding:0 10px;height:22px;display:flex;align-items:center;border-radius:2px}
#rsb{margin:0}
#deck{flex:none;height:56px;display:flex;gap:8px;align-items:stretch}
.key{display:flex;align-items:center;justify-content:center;gap:6px;border-radius:5px;background:linear-gradient(#3a3c41,#2b2d31);box-shadow:inset 0 1px 0 rgba(255,255,255,0.122),0 2px 0 #0a0a0b,0 3px 6px rgba(0,0,0,0.467);color:#d9dce0;font-size:10px;letter-spacing:1px}
.key:active,.key.d{-webkit-transform:translateY(1px);transform:translateY(1px);box-shadow:inset 0 1px 0 rgba(255,255,255,0.071),0 1px 0 #0a0a0b}
.led{width:7px;height:7px;border-radius:50%;background:#3b1410;box-shadow:inset 0 1px 1px rgba(0,0,0,0.533);flex:none}
.on>.led,.led.on{background:#ff4a2e;box-shadow:0 0 6px #ff4a2e,0 0 2px #ffb0a0 inset}
#play{flex:0 1 92px;min-width:54px;font-size:12px;flex-direction:column;gap:5px}
#play.on{color:#fff}
#play svg{width:20px;height:20px;fill:currentColor}
.win{display:flex;flex-direction:column;gap:3px;min-width:0}
.win small{font-size:8px;letter-spacing:1.2px;color:#8d9197;padding-left:2px}
.lcd{flex:1;display:flex;align-items:center;gap:4px;border-radius:4px;background:#0b0906;box-shadow:inset 0 0 0 1px #000,inset 0 2px 6px #000,0 1px 0 rgba(255,255,255,0.071);padding:0 4px;min-height:0}
.lcd b{flex:1;text-align:center;font:400 22px/1 "Consolas","Courier New",monospace;color:#ffb547;text-shadow:0 0 6px rgba(255,157,31,0.533);letter-spacing:0;cursor:ns-resize;touch-action:none;white-space:nowrap}
.lcd button{width:24px;height:24px;flex:none;border-radius:3px;background:#24211c;color:#ffcf85;font:700 15px Arial,sans-serif}
.lcd button:active{background:#4a3f2e}
#wt{flex:0 1 170px;min-width:112px}
#ws{flex:0 1 96px;min-width:54px}
#wl{flex:0 1 118px;min-width:86px}
#wpc{flex:0 1 110px;min-width:80px}
#wpc,.sm #wp{display:none}
.sm #wpc{display:flex}
#tap{flex:0 1 44px;min-width:34px;font-size:9px}
#pats,#pages{flex:1;display:flex;gap:4px}
#pats .key,#pages .key{flex:1;min-width:0;font-size:12px;flex-direction:column;gap:4px}
#wp{flex:1.6}
#wg{flex:0 1 180px;min-width:0}
.sm #wg{flex:0 1 110px}
#pats .key.l,#pages .key.l{color:#ffcf85}
#acc{flex:0 1 64px;min-width:46px;flex-direction:column;gap:5px}
#more{flex:0 0 36px;font-size:18px}
.xs .lcd b{font-size:17px}
.xs .lcd button{width:20px}
.xs #deck{gap:5px}
.xs .hd{width:96px}
.xs .hd em{display:none}
.xs .ln{width:32px;font-size:13px}
.xs .mu{width:28px}
.xs .tr{gap:4px}
.xs .st{gap:3px}
.xs #play{font-size:10px}
#grid{flex:1;min-height:0;display:flex;flex-direction:column;gap:4px}
.tr{flex:1;min-height:0;max-height:80px;display:flex;gap:6px;align-items:stretch}
.hd{width:132px;flex:none;display:flex;align-items:center;gap:7px;padding:0 8px;border-radius:4px;background:#232528;text-align:left;min-width:0;overflow:hidden}
.hd span{flex:1;min-width:0;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-size:11px;color:#e8eaed}
.hd em{font-style:normal;font:400 12px "Consolas","Courier New",monospace;color:#ffb547;flex:none}
.hd:active{background:#2e3135}
.mu{width:34px;flex:none;border-radius:4px;background:#232528;font-size:10px;display:flex;align-items:center;justify-content:center;flex-direction:column;gap:3px;color:#8d9197}
.mu .led{width:6px;height:6px}
.tr.m .mu{color:#ffcf85}
.tr.m .s.v{-webkit-filter:saturate(.15) brightness(.55);filter:saturate(.15) brightness(.55)}
.ln{width:40px;flex:none;border-radius:4px;background:#0b0906;box-shadow:inset 0 0 0 1px #000;font:400 15px "Consolas","Courier New",monospace;color:#ffb547;display:flex;align-items:center;justify-content:center;cursor:ns-resize;touch-action:none}
.st{flex:1;min-width:0;display:grid;grid-template-columns:repeat(16,minmax(0,1fr));gap:4px}
.s{position:relative;border-radius:4px;background:#2c2e32;box-shadow:inset 0 1px 0 rgba(255,255,255,0.078),0 2px 0 #0c0c0d;touch-action:none;min-width:0}
.s.g{background:#36383d}
.s.b:before{content:"";position:absolute;left:50%;top:3px;width:3px;height:3px;margin-left:-1.5px;border-radius:50%;background:rgba(255,255,255,0.22)}
.s.v{box-shadow:inset 0 1px 0 rgba(255,255,255,0.4),0 2px 0 #0c0c0d}
.s.v.a:after{content:"";position:absolute;top:28%;right:28%;bottom:28%;left:28%;border-radius:2px;background:rgba(255,255,255,0.6)}
.s.x{background:#1d1e21;box-shadow:inset 0 0 0 1px #26282c;opacity:.55}
.s.p{outline:2px solid #fff;outline-offset:-2px}
.s.p:not(.v){background:#5a5d63}
#say{flex:none;height:12px;font-size:10px;color:#8d9197;text-align:center;font-weight:400}
#say.bad{color:#ff7a62}
#veil{position:fixed;top:0;right:0;bottom:0;left:0;background:rgba(0,0,0,0.667);display:flex;align-items:center;justify-content:center;z-index:5}
.sh{width:560px;width:min(560px,94%);max-height:94%;overflow:auto;background:#212326;border-radius:8px;box-shadow:0 10px 40px #000;padding:14px;display:flex;flex-direction:column;gap:10px;touch-action:pan-y}
.sh h2{margin:0;font-size:14px;letter-spacing:1.5px;color:#e8eaed;display:flex;align-items:center;gap:10px}
.sh h2 i{width:12px;height:12px;border-radius:3px}
.rw{display:flex;gap:8px;align-items:center}
.rw>small{width:58px;flex:none;color:#8d9197;font-size:9px;letter-spacing:1.2px}
.rw .key{height:40px;flex:1;min-width:0}
.rw input,.rw select{flex:1;min-width:0;height:40px;border-radius:4px;border:0;background:#0b0906;color:#ffb547;font:400 16px "Consolas","Courier New",monospace;padding:0 10px;box-shadow:inset 0 0 0 1px #000;-webkit-user-select:text;-webkit-user-select:text;user-select:text}
.rw select{-webkit-appearance:none;-webkit-appearance:none;appearance:none}
#kb{position:relative;flex:1;height:84px}
#kb button{position:absolute;top:0;border-radius:0 0 4px 4px;font-size:9px;display:flex;align-items:flex-end;justify-content:center;padding-bottom:6px}
#kb .w{height:84px;background:linear-gradient(#e9e6df,#cfccc4);color:#333;box-shadow:inset 0 -3px 0 #a9a69e}
#kb .k{height:52px;background:linear-gradient(#2c2d30,#121314);color:#aaa;z-index:1;box-shadow:inset 0 -3px 0 #000}
#kb .on{background:linear-gradient(#ffcf85,#ff9d1f)!important;color:#1a1000!important}
.big{font:400 22px "Consolas","Courier New",monospace;color:#ffb547;text-align:center;flex:1;white-space:nowrap}
@supports not (display:grid){#rig>*+*{margin-top:6px}
#top>*+*{margin-left:8px}
#deck>*+*{margin-left:8px}
.key>*+*{margin-left:6px}
.win>*+*{margin-top:3px}
.lcd>*+*{margin-left:4px}
#pats>*+*,#pages>*+*{margin-left:4px}
#grid>*+*{margin-top:4px}
.tr>*+*{margin-left:6px}
.hd>*+*{margin-left:7px}
.mu>*+*{margin-top:3px}
.sh>*+*{margin-top:10px}
.sh h2>*+*{margin-left:10px}
.rw>*+*{margin-left:8px}
.st{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.st>*:nth-child(16n+1){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+2){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+3){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+4){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+5){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+6){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+7){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+8){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+9){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+10){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+11){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+12){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+13){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+14){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+15){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:4px;margin-top:0;margin-left:0}
.st>*:nth-child(16n+16){width:calc((100% - 60px) * 0.0625);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.st>*:nth-child(n+17){margin-top:4px}}</style>
<body><div id=rig>
<div id=top><b>S2000</b><i>Drum Machine</i><span id=rsslot></span><a href="/">&#9664; PANEL</a></div>
<div id=deck>
 <button id=play class=key aria-label="Play or stop"><svg viewBox="0 0 20 20"><path id=pi d="M5 3l12 7-12 7z"/></svg><span id=pt>PLAY</span></button>
 <div class=win id=wt><small>TEMPO</small><div class=lcd><button data-n="bpm,-1" aria-label="Slower">&minus;</button><b id=bpm tabindex=0 role=slider aria-label=Tempo>120.0</b><button data-n="bpm,1" aria-label="Faster">+</button></div></div>
 <button id=tap class=key>TAP</button>
 <div class=win id=ws><small>SWING</small><div class=lcd><b id=sw tabindex=0 role=slider aria-label=Swing>50%</b></div></div>
 <div class=win id=wl><small>STEPS (ALL)</small><div class=lcd><button data-n="len,-1" aria-label="Fewer steps">&minus;</button><b id=len tabindex=0 role=slider aria-label="Steps of every track">16</b><button data-n="len,1" aria-label="More steps">+</button></div></div>
 <div class=win id=wp><small>PATTERN</small><div id=pats></div></div>
 <div class=win id=wpc><small>PATTERN</small><div class=lcd><button data-n="pat,-1" aria-label="Pattern before">&minus;</button><b id=pat>A</b><button data-n="pat,1" aria-label="Next pattern">+</button></div></div>
 <div class=win id=wg><small>VIEW</small><div id=pages></div></div>
 <button id=acc class=key><span class=led></span>ACCENT</button>
 <button id=more class=key aria-label="More">&#8943;</button>
</div>
<div id=grid></div>
<div id=say></div>
</div>
<div id=veil hidden></div>
<script>var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var $ = function (i) { return document.getElementById(i); }, el = function (t, c, h) { var e = document.createElement(t); if (c)
    e.className = c; if (h !== undefined)
    e.innerHTML = h; return e; };
var keep = function (k, v) { try {
    return v === undefined ? localStorage[k] : localStorage[k] = v;
}
catch (e) { } };
var NN = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'], nm = function (n) { return NN[n % 12] + (Math.floor(n / 12) - 2); };
var COL = ['#ff5f45', '#ffb547', '#ffe25a', '#6fe08a', '#3fd3c3', '#4cc3ff', '#7d8cff', '#b27cff', '#ff6fb5', '#ff8a5c', '#c8e05a', '#5ae0b0', '#5aa8ff', '#a07cff', '#ff5a8a', '#e0c890'];
var KIT = [['KICK', 36], ['SNARE', 38], ['CLAP', 39], ['CLOSED HAT', 42], ['OPEN HAT', 46], ['LOW TOM', 41], ['HIGH TOM', 45], ['CRASH', 49]];
var NORMAL = 12, ACCENT = 15, SOFT = 7, MAXL = 64;
var fresh = function () { return ({ bpm: 120, sw: 50, t: KIT.map(function (_a, i) {
        var _b = __read(_a, 2), n = _b[0], no = _b[1];
        return ({ n: n, no: no, len: 16, m: 0, c: i, v: Array(16).fill(0) });
    }) }); };
var demo = function (p) { var s = function (t, a, v) {
    if (v === void 0) { v = NORMAL; }
    return a.forEach(function (i) { return p.t[t].v[i] = v; });
}; s(0, [0, 4, 8, 12], ACCENT); s(0, [10], SOFT); s(1, [4, 12]); s(2, [12], SOFT); s(3, [0, 2, 4, 6, 8, 10, 12, 14]); s(3, [2, 6, 10, 14], SOFT); s(4, [14]); return p; };
var S;
try {
    S = JSON.parse(keep('drums'));
}
catch (e) { }
if (!S || !S.p)
    S = { p: __spreadArray([demo(fresh())], __read(Array(7).fill(0).map(fresh)), false), cur: 0, ch: +(keep('ch') || 0), view: 0 };
var P = function () { return S.p[S.cur]; }, save = function () { return keep('drums', JSON.stringify(S)); };
var ws, up = 0, run = 0, k = -1, sent = '', acc = 0;
var rot = false;
var pt = function (e) { return rot ? [e.clientY, innerWidth - e.clientX] : [e.clientX, e.clientY]; };
function size() {
    rot = innerHeight > innerWidth;
    var w = rot ? innerHeight : innerWidth, h = rot ? innerWidth : innerHeight;
    $('rig').style.width = w + 'px';
    $('rig').style.height = h + 'px';
    $('rig').classList.toggle('rot', rot);
    document.body.classList.toggle('sm', w < 1000);
    document.body.classList.toggle('xs', w < 760);
    if ($('grid').children.length)
        draw();
}
addEventListener('resize', size);
size();
var say = function (t, bad) { $('say').textContent = t; $('say').className = bad ? 'bad' : ''; };
var line = function () { var p = P(); return 'seq ' + Math.round(p.bpm * 10) + ' ' + p.sw + ' ' + S.ch + ' ' + p.t.length + p.t.map(function (t) { return ' ' + t.no + ' ' + t.len + ' ' + t.m + ' ' + t.v.slice(0, t.len).map(function (x) { return x.toString(16); }).join(''); }).join(''); };
var later;
function sync() { save(); clearTimeout(later); later = setTimeout(function () { var l = line(); if (l != sent && up) {
    sent = l;
    ws.send(l);
} }, 25); }
function hear(l) {
    var a = l.split(' ');
    if (l == sent)
        return;
    var p = P(), n = +a[4];
    var i = 5;
    p.bpm = a[1] / 10;
    p.sw = +a[2];
    S.ch = +a[3];
    var old = p.t;
    p.t = [];
    for (var j = 0; j < n; j++) {
        var no = +a[i], len = +a[i + 1], m = +a[i + 2], v = __spreadArray([], __read(a[i + 3]), false).map(function (c) { return parseInt(c, 16); });
        i += 4;
        var o = old[j] || { n: 'TRACK ' + (j + 1), c: j };
        p.t.push({ n: o.n, c: o.c, no: no, len: len, m: m, v: v });
    }
    sent = l;
    save();
    draw();
}
function go() {
    ws = new WebSocket('ws://' + location.hostname + ':81/');
    ws.binaryType = 'arraybuffer';
    var got = 0;
    ws.onopen = function () { up = 1; ws.send('drums'); say(''); };
    ws.onmessage = function (e) {
        if (typeof e.data != 'string')
            return;
        var _a = __read(e.data.split(' '), 2), w = _a[0], x = _a[1];
        if (w == 'seq') {
            got = 1;
            hear(e.data);
        }
        else if (w == 'run') {
            if (!got) {
                got = 1;
                sent = '';
                sync();
            }
            run = x == '1';
            if (!run) {
                k = -1;
                head();
            }
            lamp();
        }
        else if (w == 'step') {
            k = +x;
            head();
        }
        else if (w == 'seqbad')
            say('The panel did not take the pattern', 1);
    };
    ws.onclose = function () { up = 0; run = 0; lamp(); say('Panel is gone, trying again', 1); setTimeout(go, 1000); };
}
var midi = function (a, b, c) { if (up)
    ws.send(new Uint8Array([a | S.ch, b, c])); };
function draw() {
    var _a, _b;
    var p = P(), g = $('grid');
    g.replaceChildren();
    var v0 = S.view * 16;
    p.t.forEach(function (t, ti) {
        var r = el('div', 'tr' + (t.m ? ' m' : ''));
        r.col = COL[t.c % 16];
        r.ti = ti;
        var h = el('button', 'hd', '<span></span><em></em>');
        h.children[0].textContent = t.n;
        h.children[1].textContent = nm(t.no);
        h.style.boxShadow = 'inset 3px 0 0 ' + r.col;
        h.onclick = function () { return track(ti); };
        var mu = el('button', 'mu', '<span class="led' + (t.m ? ' on' : '') + '"></span>M');
        mu.onclick = function () { t.m ^= 1; sync(); draw(); };
        mu.setAttribute('aria-label', 'Mute ' + t.n);
        var ln = el('b', 'ln', t.len);
        ln.setAttribute('role', 'slider');
        ln.setAttribute('aria-label', 'Steps of ' + t.n);
        drag(ln, 6, function (d) { setLen(t, t.len + d); ln.textContent = t.len; steps(r, t); sync(); });
        var st = el('div', 'st');
        for (var i = 0; i < 16; i++) {
            var s = el('div', 's');
            s.i = v0 + i;
            st.append(s);
        }
        r.st = st;
        r.append(h, mu, ln, st);
        g.append(r);
        steps(r, t);
    });
    var L = Math.max.apply(Math, __spreadArray(__spreadArray([], __read(p.t.map(function (t) { return t.len; })), false), [1], false));
    $('len').textContent = L;
    $('bpm').textContent = p.bpm.toFixed(1);
    $('sw').textContent = p.sw + '%';
    var pg = Math.ceil(L / 16);
    if (S.view >= pg)
        S.view = pg - 1;
    (_a = $('pages')).replaceChildren.apply(_a, __spreadArray([], __read(Array.from({ length: pg }, function (_, i) { var b = el('button', 'key' + (i == S.view ? ' l' : ''), '<span class=led></span>' + (i * 16 + 1) + (document.body.classList.contains('sm') ? '' : '-' + (i * 16 + 16))); b.onclick = function () { S.view = i; save(); draw(); }; return b; })), false));
    (_b = $('pats')).replaceChildren.apply(_b, __spreadArray([], __read(S.p.map(function (q, i) { var b = el('button', 'key' + (i == S.cur ? ' l' : ''), '<span class="led' + (i == S.cur ? ' on' : '') + '"></span>' + 'ABCDEFGH'[i]); b.onclick = function () { S.cur = i; sync(); draw(); }; return b; })), false));
    $('pat').textContent = 'ABCDEFGH'[S.cur];
    $('wg').hidden = pg < 2;
    head();
}
function steps(r, t) {
    var e_1, _a;
    try {
        for (var _b = __values(r.st.children), _c = _b.next(); !_c.done; _c = _b.next()) {
            var s = _c.value;
            var i = s.i, x = i >= t.len, v = x ? 0 : t.v[i];
            s.className = 's' + ((i >> 2) & 1 ? ' g' : '') + (i % 4 == 0 ? ' b' : '') + (x ? ' x' : '') + (v ? ' v' : '') + (v == ACCENT ? ' a' : '');
            var l = +(v / 15).toFixed(2), q = s.style;
            if (v) {
                q.background = r.col;
                q.boxShadow = '0 0 ' + l * 10 + 'px ' + r.col + ',inset 0 1px 0 rgba(255,255,255,0.4),0 2px 0 #0c0c0d';
                q.opacity = .4 + l * .6;
            }
            else
                q.background = q.boxShadow = q.opacity = '';
        }
    }
    catch (e_1_1) { e_1 = { error: e_1_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_1) throw e_1.error; }
    }
}
function head() {
    var e_2, _a, e_3, _b;
    var p = P();
    try {
        for (var _c = __values($('grid').children), _d = _c.next(); !_d.done; _d = _c.next()) {
            var r = _d.value;
            var t = p.t[r.ti];
            var at = k < 0 ? -1 : k % t.len;
            try {
                for (var _e = (e_3 = void 0, __values(r.st.children)), _f = _e.next(); !_f.done; _f = _e.next()) {
                    var s = _f.value;
                    s.classList.toggle('p', s.i == at);
                }
            }
            catch (e_3_1) { e_3 = { error: e_3_1 }; }
            finally {
                try {
                    if (_f && !_f.done && (_b = _e.return)) _b.call(_e);
                }
                finally { if (e_3) throw e_3.error; }
            }
        }
    }
    catch (e_2_1) { e_2 = { error: e_2_1 }; }
    finally {
        try {
            if (_d && !_d.done && (_a = _c.return)) _a.call(_c);
        }
        finally { if (e_2) throw e_2.error; }
    }
    var L = Math.max.apply(Math, __spreadArray([], __read(p.t.map(function (t) { return t.len; })), false));
    __spreadArray([], __read($('pages').children), false).forEach(function (b, i) { return b.firstChild.classList.toggle('on', k >= 0 && Math.floor(k % L / 16) == i); });
}
function setLen(t, n) { n = Math.max(1, Math.min(MAXL, n)); for (var i = t.len; i < n; i++)
    if (t.v[i] === undefined)
        t.v[i] = i >= 16 ? t.v[i - 16] : 0; t.len = n; }
var twice = function (t) { var L = t.len; setLen(t, L * 2); for (var i = L; i < t.len; i++)
    t.v[i] = t.v[i - L]; };
var paint = null;
$('grid').addEventListener('pointerdown', function (e) {
    var s = e.target;
    if (!s.classList.contains('s') || s.classList.contains('x'))
        return;
    e.preventDefault();
    var r = s.closest('.tr'), t = P().t[r.ti], v = t.v[s.i];
    var n;
    if (acc)
        n = !v ? ACCENT : v == NORMAL ? ACCENT : v == ACCENT ? SOFT : NORMAL;
    else
        n = v ? 0 : NORMAL;
    paint = { id: e.pointerId, r: r, t: t, n: n, last: __spreadArray([], __read(r.st.children), false).indexOf(s) };
    set(s);
    if (n && !run)
        midi(0x90, t.no, n * 8 + 7 > 127 ? 127 : n * 8 + 7), setTimeout(function () { return midi(0x80, t.no, 0); }, 120);
});
addEventListener('pointermove', function (e) {
    if (!paint || e.pointerId != paint.id)
        return;
    var s = document.elementFromPoint(e.clientX, e.clientY);
    if (!s || s.parentNode != paint.r.st)
        return;
    var a = __spreadArray([], __read(paint.r.st.children), false), i = a.indexOf(s), j = paint.last, d = i > j ? 1 : -1;
    for (var x = j + d; x != i + d; x += d)
        if (!a[x].classList.contains('x'))
            set(a[x]);
    paint.last = i;
});
addEventListener('pointerup', function (e) { if (paint && e.pointerId == paint.id)
    paint = null; });
addEventListener('pointercancel', function () { return paint = null; });
function set(s) { var t = paint.t, n = paint.n, r = paint.r; if (t.v[s.i] == n)
    return; t.v[s.i] = n; steps(r, t); sync(); }
function drag(e, px, f) {
    var y0 = null, a = 0;
    e.addEventListener('pointerdown', function (x) { x.preventDefault(); e.setPointerCapture(x.pointerId); y0 = pt(x)[1]; a = 0; });
    e.addEventListener('pointermove', function (x) { if (y0 === null)
        return; var y = pt(x)[1]; a += y0 - y; y0 = y; var n = Math.trunc(a / px); if (n) {
        a -= n * px;
        f(n);
    } });
    e.addEventListener('lostpointercapture', function () { return y0 = null; });
    e.addEventListener('wheel', function (x) { x.preventDefault(); f(x.deltaY < 0 ? 1 : -1); }, { passive: false });
    e.addEventListener('keydown', function (x) { if (x.key == 'ArrowUp' || x.key == 'ArrowRight') {
        x.preventDefault();
        f(1);
    } if (x.key == 'ArrowDown' || x.key == 'ArrowLeft') {
        x.preventDefault();
        f(-1);
    } });
}
var bpm = function (d) { var p = P(); p.bpm = Math.max(40, Math.min(300, Math.round((p.bpm + d) * 10) / 10)); $('bpm').textContent = p.bpm.toFixed(1); sync(); };
var sw = function (d) { var p = P(); p.sw = Math.max(50, Math.min(75, p.sw + d)); $('sw').textContent = p.sw + '%'; sync(); };
var lenAll = function (d) { var p = P(), L = Math.max.apply(Math, __spreadArray([], __read(p.t.map(function (t) { return t.len; })), false)) + d; p.t.forEach(function (t) { return setLen(t, L); }); sync(); draw(); };
drag($('bpm'), 3, function (d) { return bpm(d * .5); });
drag($('sw'), 5, sw);
drag($('len'), 8, lenAll);
var pat = function (d) { S.cur = (S.cur + d + 8) % 8; sync(); draw(); };
document.querySelectorAll('[data-n]').forEach(function (b) {
    var e_4, _a;
    var _b = __read(b.dataset.n.split(','), 2), w = _b[0], d = _b[1], f = function () { return w == 'bpm' ? bpm(+d) : w == 'pat' ? pat(+d) : lenAll(+d); };
    var r;
    b.addEventListener('pointerdown', function (e) { e.preventDefault(); f(); r = setTimeout(function again() { f(); r = setTimeout(again, w == 'bpm' ? 60 : 140); }, 400); });
    try {
        for (var _c = __values(['pointerup', 'pointerleave', 'pointercancel']), _d = _c.next(); !_d.done; _d = _c.next()) {
            var x = _d.value;
            b.addEventListener(x, function () { return clearTimeout(r); });
        }
    }
    catch (e_4_1) { e_4 = { error: e_4_1 }; }
    finally {
        try {
            if (_d && !_d.done && (_a = _c.return)) _a.call(_c);
        }
        finally { if (e_4) throw e_4.error; }
    }
});
var taps = [];
$('tap').addEventListener('pointerdown', function (e) {
    e.preventDefault();
    var n = performance.now();
    taps = taps.filter(function (t) { return n - t < 2500; });
    taps.push(n);
    if (taps.length > 1) {
        var b = 60000 * (taps.length - 1) / (n - taps[0]);
        P().bpm = Math.max(40, Math.min(300, Math.round(b * 10) / 10));
        $('bpm').textContent = P().bpm.toFixed(1);
        sync();
    }
});
function lamp() { $('play').classList.toggle('on', !!run); $('pt').textContent = run ? 'STOP' : 'PLAY'; $('pi').setAttribute('d', run ? 'M4 4h12v12H4z' : 'M5 3l12 7-12 7z'); }
$('play').onclick = function () { if (!up)
    return say('The panel is not there', 1); sync(); setTimeout(function () { return ws.send(run ? 'stop' : 'play'); }, 40); };
$('acc').onclick = function () { acc ^= 1; $('acc').classList.toggle('on', !!acc); };
addEventListener('keydown', function (e) { if (e.target.tagName == 'INPUT')
    return; if (e.key == ' ') {
    e.preventDefault();
    $('play').click();
} });
function sheet() {
    var kids = [];
    for (var _i = 0; _i < arguments.length; _i++) {
        kids[_i] = arguments[_i];
    }
    var v = $('veil'), s = el('div', 'sh');
    s.append.apply(s, __spreadArray([], __read(kids), false));
    v.replaceChildren(s);
    v.hidden = 0;
    v.onclick = function (e) { if (e.target == v)
        shut(); };
    return s;
}
var shut = function () { $('veil').hidden = 1; draw(); };
var rw = function (label) {
    var kids = [];
    for (var _i = 1; _i < arguments.length; _i++) {
        kids[_i - 1] = arguments[_i];
    }
    var r = el('div', 'rw');
    r.append.apply(r, __spreadArray([el('small', '', label)], __read(kids), false));
    return r;
}, key = function (t, f) { var b = el('button', 'key', t); b.onclick = f; return b; };
function track(ti) {
    var p = P(), t = p.t[ti], h = el('h2', '', '<i></i>');
    h.firstChild.style.background = COL[t.c % 16];
    h.append(t.n);
    var name = el('input');
    name.value = t.n;
    name.maxLength = 12;
    name.oninput = function () { t.n = name.value.toUpperCase() || 'TRACK'; h.lastChild.textContent = t.n; save(); };
    var big = el('div', 'big'), kb = el('div');
    kb.id = 'kb';
    var oct = Math.floor(t.no / 12);
    var show = function () {
        big.textContent = nm(t.no) + '  (' + t.no + ')';
        kb.replaceChildren();
        var W = [0, 2, 4, 5, 7, 9, 11], B = { 1: 0, 3: 1, 6: 3, 8: 4, 10: 5 };
        var _loop_1 = function (i) {
            var w = W.indexOf(i), b = el('button', w >= 0 ? 'w' : 'k', NN[i] + (i == 0 ? (oct - 2) : ''));
            var no = oct * 12 + i;
            b.style.left = w >= 0 ? (w * 100 / 7) + '%' : ((B[i] + 1) * 100 / 7 - 4.2) + '%';
            b.style.width = w >= 0 ? 'calc(' + (100 / 7) + '% - 2px)' : '8.4%';
            if (no == t.no)
                b.classList.add('on');
            b.onclick = function () { if (no > 127)
                return; t.no = no; show(); sync(); midi(0x90, no, 100); setTimeout(function () { return midi(0x80, no, 0); }, 150); };
            kb.append(b);
        };
        for (var i = 0; i < 12; i++) {
            _loop_1(i);
        }
    };
    var ln = el('div', 'big');
    var sl = function () { return ln.textContent = t.len + ' steps'; };
    sheet(h, rw('NAME', name), rw('NOTE', big, key('OCT &minus;', function () { if (oct > 0) {
        oct--;
        show();
    } }), key('OCT +', function () { if (oct < 10) {
        oct++;
        show();
    } }), key('&#9654; TEST', function () { midi(0x90, t.no, 110); setTimeout(function () { return midi(0x80, t.no, 0); }, 150); })), rw('', kb), rw('STEPS', key('&minus;', function () { setLen(t, t.len - 1); sl(); sync(); }), ln, key('+', function () { setLen(t, t.len + 1); sl(); sync(); }), key('&times; 2', function () { twice(t); sl(); sync(); })), rw('SHIFT', key('&#9664; EARLIER', function () {
        var _a;
        var v = t.v.slice(0, t.len);
        v.push(v.shift());
        (_a = t.v).splice.apply(_a, __spreadArray([0, t.len], __read(v), false));
        sync();
    }), key('LATER &#9654;', function () {
        var _a;
        var v = t.v.slice(0, t.len);
        v.unshift(v.pop());
        (_a = t.v).splice.apply(_a, __spreadArray([0, t.len], __read(v), false));
        sync();
    })), rw.apply(void 0, __spreadArray(__spreadArray(['FILL'], __read([1, 2, 4, 8].map(function (n) { return key('EVERY ' + n, function () { for (var i = 0; i < t.len; i++)
        t.v[i] = i % n ? t.v[i] : (t.v[i] || NORMAL); sync(); }); })), false), [key('CLEAR', function () { t.v.fill(0); sync(); })], false)), rw('', key('REMOVE TRACK', function () { if (p.t.length > 1) {
        p.t.splice(ti, 1);
        sync();
        shut();
    } }), key('DONE', shut)));
    show();
    sl();
}
var BEATS = { HOUSE: [124, 54, 'X...X...X...X...', '', '....x.......x...', 'o...o...o...o...', '..x...x...x...x.'],
    TECHNO: [132, 50, 'X...X...X...X...', '', '....x.......x...', 'xoxoxoxoxoxoxoxo', '..x...x...x...x.', '', '', 'x...............'],
    ELECTRO: [118, 52, 'X......x..X.....', '....X.......X...', '....x.......x...', 'x.x.x.x.x.x.x.x.', '', '..........o..o..', '.............o..'],
    'HIP HOP': [90, 62, 'X......xX.x.....', '....X.......X...', '', 'x.x.x.x.x.x.x.x.', '..............o.'],
    BREAKS: [132, 54, 'X.x.......xx......xX......x.....', '....X..o.o..X..o.o..X..o.o..X...', '', 'x.x.x.x.x.x.x.x.', '..............x...............x.', '', '', 'x...............................'],
    DNB: [174, 50, 'X.........X.....X.........x..x..', '....X.......X.......X..o....X..o', '', 'x.o.x.o.x.o.x.o.', '..............x...............x.', '', '', 'x...............................'],
    GABBA: [190, 50, 'X...X...X...X...', '', '....o.......o...', '..x...x...x...x.', '', '', '', 'x...............'] };
var before = null;
function beat(name) {
    var _a = __read(BEATS[name]), b = _a[0], sw = _a[1], r = _a.slice(2), p = P(), L = r.reduce(function (m, s) { return Math.max(m, s.length); }, 16);
    before = { i: S.cur, p: JSON.parse(JSON.stringify(p)) };
    KIT.forEach(function (_a, i) {
        var _b = __read(_a, 2), n = _b[0], no = _b[1];
        if (!p.t[i])
            p.t.push({ n: n, no: no, len: L, m: 0, c: i, v: [] });
    });
    p.t.forEach(function (t, i) { var s = r[i] || ''; t.len = L; t.m = 0; t.v = Array.from({ length: L }, function (_, j) { return s ? { X: ACCENT, x: NORMAL, o: SOFT }[s[j % s.length]] || 0 : 0; }); });
    p.bpm = b;
    p.sw = sw;
    S.view = 0;
    sync();
    say(name + ' in pattern ' + 'ABCDEFGH'[S.cur] + ', ' + b + ' BPM. Yours is back with \u22ef then UNDO BEAT.');
}
var names = null;
function programs(sel) {
    return __awaiter(this, void 0, void 0, function () {
        var AK_1, hex, r, x, m, n, i, q, r2, y, no_1, e_5;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    sel.replaceChildren(new Option('Asking the S2000...', ''));
                    sel.disabled = 1;
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 6, , 7]);
                    AK_1 = '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.', hex = function (a) { return a.map(function (b) { return b.toString(16).padStart(2, 0); }).join(''); };
                    return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: hex([0xF0, 0x47, 0, 2, 0x48, 0xF7]) })];
                case 2:
                    r = _a.sent();
                    return [4, r.text()];
                case 3:
                    x = _a.sent();
                    if (!r.ok)
                        throw Error(x);
                    m = (x.match(/f0.*?f7/i) || [''])[0].match(/../g).map(function (b) { return parseInt(b, 16); }), n = m[5] | m[6] << 7;
                    names = [];
                    for (i = 0; i < n; i++)
                        names.push(m.slice(7 + 12 * i, 19 + 12 * i).map(function (c) { return AK_1[c] || ' '; }).join('').trim());
                    q = names.map(function (_, i) { return [0xF0, 0x47, 0, 0x27, 0x48, i & 127, i >> 7, 0, 15, 0, 1, 0, 0xF7]; });
                    return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: q.map(hex).join('') })];
                case 4:
                    r2 = _a.sent();
                    return [4, r2.text()];
                case 5:
                    y = _a.sent();
                    no_1 = (y.match(/f0.*?f7/gi) || []).map(function (z) { var b = z.match(/../g).map(function (c) { return parseInt(c, 16); }); return b[12] | b[13] << 4; });
                    sel.replaceChildren.apply(sel, __spreadArray([new Option('Pick a program', '')], __read(names.map(function (s, i) { return new Option(s + (no_1[i] !== undefined ? '  (PC ' + (no_1[i] + 1) + ')' : ''), no_1[i] !== undefined ? no_1[i] : ''); })), false));
                    sel.disabled = 0;
                    return [3, 7];
                case 6:
                    e_5 = _a.sent();
                    sel.replaceChildren(new Option('No answer from the S2000', ''));
                    return [3, 7];
                case 7: return [2];
            }
        });
    });
}
$('more').onclick = function () {
    var p = P(), ch = el('select');
    for (var i = 0; i < 16; i++)
        ch.add(new Option('MIDI ' + (i + 1), i));
    ch.value = S.ch;
    ch.onchange = function () { S.ch = +ch.value; sync(); };
    var pr = el('select');
    pr.onchange = function () { if (pr.value !== '')
        midi(0xC0, +pr.value, 0); };
    programs(pr);
    sheet(el('h2', '', 'PATTERN ' + 'ABCDEFGH'[S.cur]), rw('S2000', ch, pr), rw('TRACKS', key('+ ADD TRACK', function () { if (p.t.length < 16) {
        var L = Math.max.apply(Math, __spreadArray([], __read(p.t.map(function (t) { return t.len; })), false));
        p.t.push({ n: 'TRACK ' + (p.t.length + 1), no: 37 + p.t.length, len: L, m: 0, c: p.t.length, v: Array(L).fill(0) });
        sync();
        shut();
    } }), key('UNMUTE ALL', function () { p.t.forEach(function (t) { return t.m = 0; }); sync(); shut(); })), rw.apply(void 0, __spreadArray(['BEATS'], __read(Object.keys(BEATS).slice(0, 4).map(function (n) { return key(n, function () { beat(n); shut(); }); })), false)), rw.apply(void 0, __spreadArray(__spreadArray([''], __read(Object.keys(BEATS).slice(4).map(function (n) { return key(n, function () { beat(n); shut(); }); })), false), [key('UNDO BEAT', function () { if (!before)
            return say('No beat to undo'); S.p[before.i] = before.p; S.cur = before.i; before = null; sync(); shut(); say('Your pattern is back'); })], false)), rw.apply(void 0, __spreadArray(['COPY TO'], __read('ABCDEFGH'.split('').map(function (c, i) { return key(c, function () { if (i != S.cur) {
        S.p[i] = JSON.parse(JSON.stringify(p));
        save();
        say('Copied to ' + c);
    } }); })), false)), rw('', key('CLEAR STEPS', function () { p.t.forEach(function (t) { return t.v.fill(0); }); sync(); shut(); }), key('NEW KIT', function () { S.p[S.cur] = fresh(); sync(); shut(); }), key('DONE', shut)));
};
draw();
lamp();
go();
</script><script src=/rs.js></script></html>
)WDRUM";
static const char WEB_SCOPE[] PROGMEM = R"WSCOP(<!doctype html><html lang=en><meta charset=utf-8><script>(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#070908">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>S2000 scopes</title>
<style>*{box-sizing:border-box;-webkit-user-select:none;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
body{margin:0;height:100vh;overflow:hidden;background:#070908;color:#9fb8a6;font:700 10px/1 "Helvetica Neue Condensed","Arial Narrow","Roboto Condensed",Arial,sans-serif;letter-spacing:.5px}
#top{position:fixed;left:0;right:0;top:0;height:34px;display:flex;align-items:center;gap:6px;padding:0 8px 0 8px;padding:0 max(8px,env(safe-area-inset-right)) 0 max(8px,env(safe-area-inset-left));background:#0c0f0d;box-shadow:0 1px 0 rgba(255,255,255,0.071)}
#top b{font-size:13px;letter-spacing:1.8px;color:#7dffb0;text-shadow:0 0 8px rgba(43,255,138,0.4);margin-right:auto;white-space:nowrap}
button,a.b{font:inherit;letter-spacing:1px;color:#cfe9d8;background:#151a17;border:1px solid #2f3a33;border-radius:4px;height:24px;min-width:34px;padding:0 9px;display:flex;align-items:center;justify-content:center;text-decoration:none;cursor:pointer}
button.on{background:#1d3a2a;border-color:#4fe08f;color:#fff}
#say{position:fixed;left:0;right:0;bottom:4px;bottom:max(4px,env(safe-area-inset-bottom));text-align:center;font-weight:400;color:#6f8a78;pointer-events:none}
#say.bad{color:#ff8a6a}
canvas{position:fixed;left:0;top:34px;display:block;touch-action:manipulation}
#rsb{margin:0}
@supports not (display:grid){#top>*+*{margin-left:6px}
}</style>
<div id=top><b>SCOPES</b><button data-m=16 class=on>16</button><button data-m=8>8</button><button data-m=2>2</button><button data-m=1>1</button><button id=fr title="Hold the picture">HOLD</button><a class=b href=/>BACK</a></div>
<canvas id=cv></canvas><div id=say>connecting</div>
<script>var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var e_1, _a;
var $ = function (i) { return document.getElementById(i); }, cv = $('cv'), cx = cv.getContext('2d'), NAMES = 'C C# D D# E F F# G G# A A# B'.split(' ');
var ws, up = 0, mode = +(localStorage.scMode || 16), pick = JSON.parse(localStorage.scPick || '[0,1]'), hold = 0, seen = 0, old = 0, nseen = 0;
var V = new Map();
function say(t, b) { $('say').textContent = t; $('say').className = b ? 'bad' : ''; }
function go() {
    ws = new WebSocket('ws://' + location.hostname + ':81/');
    ws.binaryType = 'arraybuffer';
    ws.onopen = function () { up = 1; ws.send('scope'); say(''); };
    ws.onmessage = function (e) {
        var e_2, _a, e_3, _b;
        if (typeof e.data != 'string' || e.data.slice(0, 3) != 'vox')
            return;
        if (e.data == 'vox old') {
            old = 1;
            say('This needs Rosetta 0.49J or newer on the S2000', 1);
            return;
        }
        old = 0;
        seen = performance.now();
        nseen++;
        if (hold)
            return;
        try {
            for (var _c = __values(V.values()), _d = _c.next(); !_d.done; _d = _c.next()) {
                var v = _d.value;
                v.want = 0;
            }
        }
        catch (e_2_1) { e_2 = { error: e_2_1 }; }
        finally {
            try {
                if (_d && !_d.done && (_a = _c.return)) _a.call(_c);
            }
            finally { if (e_2) throw e_2.error; }
        }
        try {
            for (var _e = __values(e.data.split(' ').slice(1)), _f = _e.next(); !_f.done; _f = _e.next()) {
                var w = _f.value;
                var ch = parseInt(w[0], 16), key = parseInt(w.slice(1, 3), 16), l = parseInt(w.slice(3), 16) / 4095, k = ch + ':' + key;
                var v = V.get(k);
                if (v)
                    v.want = Math.max(v.want, l);
                else
                    V.set(k, { ch: ch, key: key, want: l, lvl: 0, ph: Math.random() });
            }
        }
        catch (e_3_1) { e_3 = { error: e_3_1 }; }
        finally {
            try {
                if (_f && !_f.done && (_b = _e.return)) _b.call(_e);
            }
            finally { if (e_3) throw e_3.error; }
        }
    };
    ws.onclose = function () { up = 0; say('The panel is not there: trying again', 1); setTimeout(go, 1500); };
}
go();
setInterval(function () { if (up && !old && performance.now() - seen > 3000)
    say('No voices from the S2000 yet (is it on, and a disk not loading?)', 1);
else if (up && !old && $('say').className)
    say(''); }, 1000);
var HUE = [150, 190, 90, 40, 280, 330, 210, 20, 60, 0, 170, 250, 120, 300, 230, 10], SHAPE = function (c) { return c == 9 ? 4 : c % 4; };
function wave(s, ph) {
    var p = ph - Math.floor(ph);
    switch (s) {
        case 0: return 1 - 2 * p;
        case 1: return p < .5 ? .8 : -.8;
        case 2: return p < .5 ? 4 * p - 1 : 3 - 4 * p;
        case 3: return Math.sin(6.2832 * p);
        default: {
            var n = Math.sin(ph * 91.7) * 43758.5453;
            return (n - Math.floor(n)) * 2 - 1;
        }
    }
}
function sizes() { var r = devicePixelRatio || 1, w = innerWidth, h = innerHeight - 34; cv.width = w * r; cv.height = h * r; cv.style.width = w + 'px'; cv.style.height = h + 'px'; cx.setTransform(r, 0, 0, r, 0, 0); }
addEventListener('resize', sizes);
sizes();
function tiles() {
    var w = cv.clientWidth, h = cv.clientHeight - 14, mh = mode >= 8 ? Math.round(h * .34) : mode == 2 ? Math.round(h * .4) : 0, t = [];
    t.push({ x: 4, y: 4, w: w - 8, h: (mode == 1 ? h : mode >= 8 ? mh : mh) - 8, ch: -1 });
    if (mode == 1) {
        t[0].ch = pick[0];
        return t;
    }
    var n = mode == 16 ? 16 : mode == 8 ? 8 : 2, cols = mode == 16 ? (w > h ? 8 : 4) : mode == 8 ? (w > h ? 4 : 2) : (w > h ? 2 : 1), rows = Math.ceil(n / cols), gy = mh, cw = (w - 4) / cols, chh = (h - gy - 4) / rows;
    var list = mode == 2 ? pick : mode == 8 ? busiest() : __spreadArray([], __read(Array(16).keys()), false);
    for (var i = 0; i < n; i++)
        t.push({ x: 4 + (i % cols) * cw, y: gy + Math.floor(i / cols) * chh, w: cw - 4, h: chh - 4, ch: list[i] });
    return t;
}
function busiest() {
    var e_4, _a;
    var s = Array(16).fill(0);
    try {
        for (var _b = __values(V.values()), _c = _b.next(); !_c.done; _c = _b.next()) {
            var v = _c.value;
            s[v.ch] += v.lvl + (v.want > 0 ? 1 : 0);
        }
    }
    catch (e_4_1) { e_4 = { error: e_4_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_4) throw e_4.error; }
    }
    return __spreadArray([], __read(Array(16).keys()), false).sort(function (a, b) { return s[b] - s[a] || a - b; }).slice(0, 8).sort(function (a, b) { return a - b; });
}
cv.onclick = function (e) {
    var e_5, _a;
    var r = cv.getBoundingClientRect(), x = e.clientX - r.left, y = e.clientY - r.top;
    try {
        for (var _b = __values(tiles()), _c = _b.next(); !_c.done; _c = _b.next()) {
            var t = _c.value;
            if (t.ch >= 0 && x >= t.x && x < t.x + t.w && y >= t.y && y < t.y + t.h) {
                if (mode == 1) {
                    mode = 16;
                }
                else {
                    pick = [t.ch, pick[0] == t.ch ? pick[1] : pick[0]];
                    mode = mode == 2 ? 1 : 2;
                    if (mode == 1)
                        pick = [t.ch, pick[1]];
                }
                save();
                return;
            }
        }
    }
    catch (e_5_1) { e_5 = { error: e_5_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_5) throw e_5.error; }
    }
};
function save() {
    var e_6, _a;
    localStorage.scMode = mode;
    localStorage.scPick = JSON.stringify(pick);
    try {
        for (var _b = __values(document.querySelectorAll('[data-m]')), _c = _b.next(); !_c.done; _c = _b.next()) {
            var b = _c.value;
            b.className = +b.dataset.m == mode ? 'on' : '';
        }
    }
    catch (e_6_1) { e_6 = { error: e_6_1 }; }
    finally {
        try {
            if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
        }
        finally { if (e_6) throw e_6.error; }
    }
}
var _loop_1 = function (b) {
    b.onclick = function () { mode = +b.dataset.m; save(); };
};
try {
    for (var _b = __values(document.querySelectorAll('[data-m]')), _c = _b.next(); !_c.done; _c = _b.next()) {
        var b = _c.value;
        _loop_1(b);
    }
}
catch (e_1_1) { e_1 = { error: e_1_1 }; }
finally {
    try {
        if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
    }
    finally { if (e_1) throw e_1.error; }
}
save();
$('fr').onclick = function () { hold = !hold; $('fr').className = hold ? 'on' : ''; };
function draw(t) {
    var e_7, _a, e_8, _b;
    var now = performance.now() / 1000, dt = Math.min(.1, now - (draw.l || now));
    draw.l = now;
    if (!hold)
        try {
            for (var V_1 = __values(V), V_1_1 = V_1.next(); !V_1_1.done; V_1_1 = V_1.next()) {
                var _c = __read(V_1_1.value, 2), k = _c[0], v = _c[1];
                v.lvl += (v.want - v.lvl) * Math.min(1, dt * (v.want > v.lvl ? 18 : 6));
                if (v.want == 0 && v.lvl < .004)
                    V.delete(k);
            }
        }
        catch (e_7_1) { e_7 = { error: e_7_1 }; }
        finally {
            try {
                if (V_1_1 && !V_1_1.done && (_a = V_1.return)) _a.call(V_1);
            }
            finally { if (e_7) throw e_7.error; }
        }
    var w = cv.clientWidth, h = cv.clientHeight;
    cx.fillStyle = '#070908';
    cx.fillRect(0, 0, w, h);
    var _loop_2 = function (T) {
        scope(T, T.ch < 0 ? __spreadArray([], __read(V.values()), false) : __spreadArray([], __read(V.values()), false).filter(function (v) { return v.ch == T.ch; }), hold ? draw.h : now);
    };
    try {
        for (var _d = __values(tiles()), _e = _d.next(); !_e.done; _e = _d.next()) {
            var T = _e.value;
            _loop_2(T);
        }
    }
    catch (e_8_1) { e_8 = { error: e_8_1 }; }
    finally {
        try {
            if (_e && !_e.done && (_b = _d.return)) _b.call(_d);
        }
        finally { if (e_8) throw e_8.error; }
    }
    if (!hold)
        draw.h = now;
    requestAnimationFrame(draw);
}
function scope(T, vs, now) {
    var e_9, _a, e_10, _b;
    var x = T.x, y = T.y, w = T.w, h = T.h, ch = T.ch, mid = y + h / 2, big = ch < 0 || mode <= 2, hue = ch < 0 ? 140 : HUE[ch];
    cx.fillStyle = '#0b100d';
    cx.fillRect(x, y, w, h);
    cx.strokeStyle = '#18241d';
    cx.lineWidth = 1;
    cx.beginPath();
    for (var i = 1; i < 8; i++) {
        var gx = x + w * i / 8;
        cx.moveTo(gx, y);
        cx.lineTo(gx, y + h);
    }
    for (var i = 1; i < 4; i++) {
        var gy = y + h * i / 4;
        cx.moveTo(x, gy);
        cx.lineTo(x + w, gy);
    }
    cx.stroke();
    cx.strokeStyle = '#22332a';
    cx.strokeRect(x + .5, y + .5, w - 1, h - 1);
    var lo = null, sum = 0;
    try {
        for (var vs_1 = __values(vs), vs_1_1 = vs_1.next(); !vs_1_1.done; vs_1_1 = vs_1.next()) {
            var v = vs_1_1.value;
            sum += v.lvl;
            if (!lo || v.key < lo.key)
                lo = v;
        }
    }
    catch (e_9_1) { e_9 = { error: e_9_1 }; }
    finally {
        try {
            if (vs_1_1 && !vs_1_1.done && (_a = vs_1.return)) _a.call(vs_1);
        }
        finally { if (e_9) throw e_9.error; }
    }
    var f0 = lo ? 440 * Math.pow(2, (lo.key - 69) / 12) : 110, win = Math.min(.04, Math.max(.004, 3 / f0)), t0 = lo ? now - ((now * f0) % 1) / f0 : now;
    var g = 1 / Math.max(1, Math.sqrt(vs.length)) * .9, n = Math.max(60, Math.min(w, 400) | 0);
    cx.beginPath();
    for (var i = 0; i <= n; i++) {
        var tt = t0 + win * i / n;
        var s = 0;
        try {
            for (var vs_2 = (e_10 = void 0, __values(vs)), vs_2_1 = vs_2.next(); !vs_2_1.done; vs_2_1 = vs_2.next()) {
                var v = vs_2_1.value;
                var f = 440 * Math.pow(2, (v.key - 69) / 12);
                s += v.lvl * wave(SHAPE(v.ch), tt * f + (v === lo ? 0 : v.ph));
            }
        }
        catch (e_10_1) { e_10 = { error: e_10_1 }; }
        finally {
            try {
                if (vs_2_1 && !vs_2_1.done && (_b = vs_2.return)) _b.call(vs_2);
            }
            finally { if (e_10) throw e_10.error; }
        }
        var yy = mid - Math.max(-1, Math.min(1, s * g)) * h * .45;
        i ? cx.lineTo(x + w * i / n, yy) : cx.moveTo(x, yy);
    }
    cx.lineJoin = 'round';
    cx.strokeStyle = "hsla(".concat(hue, ",100%,60%,.22)");
    cx.lineWidth = big ? 6 : 4;
    cx.stroke();
    cx.strokeStyle = "hsl(".concat(hue, ",100%,").concat(vs.length ? 70 : 40, "%)");
    cx.lineWidth = big ? 1.8 : 1.3;
    cx.stroke();
    cx.fillStyle = "hsl(".concat(hue, ",70%,70%)");
    cx.font = "700 ".concat(big ? 12 : 10, "px Arial");
    cx.fillText(ch < 0 ? 'ALL' : 'CH ' + (ch + 1), x + 6, y + (big ? 16 : 13));
    var names = __spreadArray([], __read(new Set(vs.filter(function (v) { return v.lvl > .02; }).sort(function (a, b) { return a.key - b.key; }).map(function (v) { return NAMES[v.key % 12] + (Math.floor(v.key / 12) - 1); }))), false).slice(0, big ? 8 : 3).join(' ');
    cx.fillStyle = '#8fb39c';
    cx.font = "400 ".concat(big ? 11 : 9, "px Consolas,monospace");
    cx.fillText(names, x + (big ? 60 : 6), y + (big ? 16 : h - 6));
    var m = Math.min(1, sum);
    cx.fillStyle = "hsla(".concat(hue, ",100%,60%,.8)");
    cx.fillRect(x + w - 5, y + h - h * m, 3, h * m);
    if (ch < 0)
        cx.fillStyle = '#4d6656', cx.font = '400 9px Arial', cx.fillText(Math.round(win * 1000) + ' ms', x + w - 44, y + h - 6);
}
requestAnimationFrame(draw);
</script><script src=/rs.js></script></html>
)WSCOP";
static const char WEB_MODS[] PROGMEM = R"WMODS(<!doctype html><html lang=en><meta charset=utf-8><script>window.__CSSV=[["body",{"--print":"#121315"}]];window.__TA=["#k"];window.__GF=[[".pick","",[1,1],8],[".quick","",[1,1,1],8],[".quick.q4","",[1,1,1,1],0]];(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,viewport-fit=cover"><meta name=theme-color content="#141516"><title>S2000 mod matrix</title>
<style>*{box-sizing:border-box}
body{margin:0 auto;padding:14px 14px 110px;background:#15131f;color:#eceaf6;font:600 15px/1.35 "Helvetica Neue",Arial,sans-serif;max-width:600px}
h1{font-size:20px;margin:0;letter-spacing:-.4px}
header{display:flex;align-items:center;justify-content:space-between;margin-bottom:10px}
#rsslot{margin:0 14px 0 auto}
a{color:#b9a5ff;padding:10px 0}
h2{font-size:13px;letter-spacing:1px;text-transform:uppercase;color:#9d97b8;margin:22px 0 4px}
button,select{font:inherit;color:inherit;border:0;border-radius:7px;background:#2c2841;padding:12px;min-height:48px}
button:disabled,select:disabled{opacity:.4}
button:focus-visible,select:focus-visible,input:focus-visible{outline:2px solid #fff;outline-offset:2px}
.pick{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.pick #p{grid-column:1/3}
#s{min-height:22px;margin:10px 0 0;font-weight:500;color:#9d97b8}
#s.bad{color:#ff9b8a}
.hint{font-weight:500;color:#9d97b8;font-size:13px;margin:2px 0 6px}
#mx{display:grid;grid-template-columns:70px repeat(14,1fr);gap:2px;margin-top:6px;font-size:10px;touch-action:manipulation}
#mx span{display:flex;align-items:center;justify-content:center;min-height:30px;color:#9d97b8}
#mx .d{justify-content:flex-start;font-size:12px;color:#eceaf6;cursor:pointer}
#mx .t{writing-mode:vertical-rl;-webkit-transform:rotate(180deg);transform:rotate(180deg);min-height:44px;font-size:10px}
#mx .c{background:#201d30;border-radius:4px;cursor:pointer}
#mx .c.no{background:#18161f;cursor:default}
#mx .c i{display:block;border-radius:50%;background:#7dffb0}
#mx .c i.n{background:#ffb86b}
#mx .c i.z{background:none;border:2px solid #6b4be8;width:12px!important;height:12px!important}
.f{display:grid;grid-template-columns:96px 1fr 44px;gap:10px;align-items:center;min-height:46px}
.f output{text-align:right;font-variant-numeric:tabular-nums}
.f.new output{color:#ffb86b}
.r{display:grid;grid-template-columns:96px 1fr;gap:10px;align-items:center;margin-top:6px}
.r select{min-height:40px;padding:8px}
.r+.f{margin-top:-4px}
.off{opacity:.55}
input[type=range]{width:100%;height:44px;margin:0;background:rgba(0,0,0,0);accent-color:#6b4be8;touch-action:pan-y}
.quick{display:grid;grid-template-columns:1fr 1fr 1fr;gap:8px}
.quick.q4{grid-template-columns:repeat(4,1fr)}
.quick small{display:block;font-weight:500;color:#9d97b8;font-size:12px}
#k{position:fixed;left:0;right:0;bottom:0;display:flex;gap:4px;padding:8px 8px calc(8px + 0px);padding:8px 8px calc(8px + env(safe-area-inset-bottom));background:#0d0b15;touch-action:none;-webkit-user-select:none;-webkit-user-select:none;user-select:none}
#k button{flex:1;padding:0;min-height:62px;background:#eceaf6;color:#15131f;border-radius:5px}
#k button.d{background:#6b4be8;color:#fff}
html{background:#c9cdd1}
body{--print:#121315;color:var(--print);font-weight:700;letter-spacing:.2px;min-height:100vh;max-width:none;background:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='600' height='200'%3E%3Cfilter id='n' x='0' y='0' width='1' height='1'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.006 .75' numOctaves='3' stitchTiles='stitch'/%3E%3CfeColorMatrix values='0 0 0 0 .1 0 0 0 0 .11 0 0 0 0 .13 0 0 0 1.1 -.4'/%3E%3C/filter%3E%3Crect width='600' height='200' filter='url(%23n)'/%3E%3C/svg%3E"),
 linear-gradient(103deg,#dfe2e5,#f6f7f8 14%,#ccd0d4 30%,#eceef0 46%,#bcc1c6 63%,#e8eaec 80%,#c6cacf);background-attachment:fixed}
body>*{max-width:600px;margin-left:auto;margin-right:auto}
header{max-width:none;margin:-14px -14px 14px;padding:7px 14px;padding:7px max(14px,calc(50% - 286px));background:#141516;color:#e4e6e8;box-shadow:0 1px 0 #fff}
h1{font:italic 700 19px Georgia,"Times New Roman",serif;letter-spacing:0}
header a{display:inline-flex;align-items:center;height:28px;padding:0 10px;color:#e4e6e8;background:#222427;border:1px solid #74777a;border-radius:2px;text-decoration:none;font-size:11px;letter-spacing:1px;text-transform:uppercase}
a{color:var(--print)}
h2{color:var(--print);font-size:12px;letter-spacing:2px;text-transform:uppercase;border-bottom:1.5px solid var(--print);padding-bottom:4px}
button,summary,label.b{color:var(--print);border-radius:3px;background:linear-gradient(#f4f5f6,#d3d6d9 30%,#aeb3b8);box-shadow:inset 0 1px 0 #fff,inset 1px 0 0 rgba(255,255,255,0.6),0 0 0 1px #2a2c2f,0 2px 3px rgba(0,0,0,0.467);letter-spacing:.5px}
button:active{background:#a3a8ad;box-shadow:inset 0 2px 3px rgba(0,0,0,0.4),0 0 0 1px #333}
button[aria-pressed=true],details[open] summary,.two .l{color:var(--print);background:linear-gradient(#fff,#f0939f);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 0 10px 1px rgba(255,45,70,0.6)}
.go,label.b{color:var(--print);background:linear-gradient(#fff,#a8e6b9);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 2px 3px rgba(0,0,0,0.467),0 0 10px 1px rgba(31,202,79,0.4)}
button small,.quick small{color:#3a3d41}
select,input[type=text],input:not([type]),#name,li input{color:#ffb547;background:#0b0906;border:0;border-radius:3px;box-shadow:inset 0 0 0 1px #000,inset 0 2px 6px #000,0 1px 0 rgba(255,255,255,0.6);font-family:Consolas,"Courier New",monospace;font-weight:400}
select{-webkit-appearance:none;-webkit-appearance:none;appearance:none;padding-right:28px;background:#0b0906 url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='10' height='6'%3E%3Cpath d='M0 0h10L5 6z' fill='%23ffb547'/%3E%3C/svg%3E") no-repeat right 10px center}
li input{background:#0b0906;color:#ffb547}
.f output{color:#ffb547;background:#0b0906;border-radius:3px;padding:6px 4px;box-shadow:inset 0 0 0 1px #000;font:400 14px Consolas,"Courier New",monospace}
.f.new output{color:#ff6a7c}
input[type=range]{-webkit-appearance:none;-webkit-appearance:none;appearance:none;background:none}
input[type=range]::-webkit-slider-runnable-track{height:6px;border-radius:3px;background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
input[type=range]::-moz-range-track{height:6px;border-radius:3px;background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:20px;height:32px;margin-top:-13px;border-radius:3px;border:0;background:linear-gradient(90deg,#9aa0a5,#f4f5f6 30%,#c8ccd0 46%,#0b0c0d 47%,#0b0c0d 53%,#c8ccd0 54%,#eef0f1 70%,#8d9398);box-shadow:0 0 0 1px #111,0 3px 4px rgba(0,0,0,0.533)}
input[type=range]::-moz-range-thumb{width:20px;height:32px;border-radius:3px;border:0;background:linear-gradient(90deg,#9aa0a5,#f4f5f6 30%,#c8ccd0 46%,#0b0c0d 47%,#0b0c0d 53%,#c8ccd0 54%,#eef0f1 70%,#8d9398);box-shadow:0 0 0 1px #111,0 3px 4px rgba(0,0,0,0.533)}
input[type=range]:disabled{opacity:.45}
input[type=checkbox]{accent-color:#121315}
#s,#xs,#gs,.hint,small,li i{color:#3a3d41}
#s.bad,#xs.bad,#w.x,li button{color:#b3001b}
#s.ok{color:#0a7d32}
li{border-bottom-color:rgba(0,0,0,0.2)}
#bar{background:#0b0c0d;box-shadow:inset 0 1px 2px #000,0 1px 0 #fff}
#bar b{background:linear-gradient(90deg,#1fca4f,#a8ffbf)}
#k{max-width:none;background:#141516;box-shadow:0 -1px 0 #fff}
#k button{color:#121315;background:linear-gradient(#fff,#e6e8ea 80%,#c9cdd1);box-shadow:inset 0 -3px 0 #b3b8bd,0 0 0 1px #000;border-radius:0 0 4px 4px}
#k button.d{color:#fff;background:linear-gradient(#ffb3bd,#ff2d46);box-shadow:0 0 0 1px #000,0 0 12px 2px rgba(255,45,70,0.6)}
#mx{background:#191a1b;padding:6px;border-radius:3px;box-shadow:inset 0 0 0 1px #000,0 1px 0 rgba(255,255,255,0.467)}
#mx span{color:#9fa3a8}
#mx .d{color:#e4e6e8}
#mx .c{background:#2a2c2f}
#mx .c.no{background:#1e1f21}
#mx .c i{background:#3ddc84;box-shadow:0 0 6px #3ddc84}
#mx .c i.n{background:#ffb300;box-shadow:0 0 6px #ffb300}
#mx .c i.z{background:none;border-color:#e4e6e8;box-shadow:none}
@supports not (--a:0){body{color:#121315}
a{color:#121315}
h2{color:#121315;border-bottom:1.5px solid #121315}
button,summary,label.b{color:#121315}
button[aria-pressed=true],details[open] summary,.two .l{color:#121315}
.go,label.b{color:#121315}}
@supports not (display:grid){#k>*+*{margin-left:4px}
.pick{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.pick>*:nth-child(2n+1){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.pick>*:nth-child(2n+2){width:calc((100% - 8px) * 0.5);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.pick>*:nth-child(n+3){margin-top:8px}
#mx{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#mx>*:nth-child(15n+1){width:70px;-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+2){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+3){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+4){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+5){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+6){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+7){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+8){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+9){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+10){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+11){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+12){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+13){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+14){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:2px;margin-top:0;margin-left:0}
#mx>*:nth-child(15n+15){width:calc((100% - 98px) * 0.07143);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#mx>*:nth-child(n+16){margin-top:2px}
.f{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap;-webkit-align-items:center;align-items:center}
.f>*:nth-child(3n+1){width:96px;-webkit-flex:none;flex:none;margin-right:10px;margin-top:0;margin-left:0}
.f>*:nth-child(3n+2){width:calc((100% - 160px) * 1);-webkit-flex:none;flex:none;margin-right:10px;margin-top:0;margin-left:0}
.f>*:nth-child(3n+3){width:44px;-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.f>*:nth-child(n+4){margin-top:10px}
.r{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap;-webkit-align-items:center;align-items:center}
.r>*:nth-child(2n+1){width:96px;-webkit-flex:none;flex:none;margin-right:10px;margin-top:0;margin-left:0}
.r>*:nth-child(2n+2){width:calc((100% - 106px) * 1);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.r>*:nth-child(n+3){margin-top:10px}
.quick{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.quick>*:nth-child(3n+1){width:calc((100% - 16px) * 0.33333);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.quick>*:nth-child(3n+2){width:calc((100% - 16px) * 0.33333);-webkit-flex:none;flex:none;margin-right:8px;margin-top:0;margin-left:0}
.quick>*:nth-child(3n+3){width:calc((100% - 16px) * 0.33333);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.quick>*:nth-child(n+4){margin-top:8px}
.quick.q4{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.quick.q4>*:nth-child(4n+1){width:calc((100% - 0px) * 0.25);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.quick.q4>*:nth-child(4n+2){width:calc((100% - 0px) * 0.25);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.quick.q4>*:nth-child(4n+3){width:calc((100% - 0px) * 0.25);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.quick.q4>*:nth-child(4n+4){width:calc((100% - 0px) * 0.25);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}}</style>
<header><h1>Mod matrix</h1><span id=rsslot></span><a href="/analog">Analog</a>&nbsp;&nbsp;<a href="/knobs">Knobs</a>&nbsp;&nbsp;<a href="/">Pads</a></header>
<div class=pick><select id=p aria-label=Program disabled></select><select id=g aria-label=Keygroup disabled></select><button id=u disabled>Undo all</button></div>
<p id=s role=status>Asking the S2000...</p>
<h2>Quick starts</h2>
<div class=quick><button id=q0 disabled>Wobble<small>LFO 2 into the filter</small></button><button id=q1 disabled>Wah<small>Mod wheel into the filter</small></button><button id=q2 disabled>Auto pan<small>LFO 2 into pan</small></button></div><h2>SPACE movers</h2><p class=hint>OG SYSTEMs' idea: the things that move on the SPACE page, made by the S2000's own LFOs, so they keep moving with no phone.</p><div class="quick q4"><button id=q3 disabled>&#x2708;&#xFE0F; Plane<small>across, pitch drops away</small></button><button id=q4 disabled>&#x1F681; Drone<small>buzz, drifts about</small></button><button id=q5 disabled>&#x1F409; Dragon<small>big swoops, wings in the filter</small></button><button id=q6 disabled>&#x1F40B; Whale<small>slow, deep, breathing</small></button></div>
<h2>Routes</h2>
<p class=hint>Tap a square: that source goes into that route. Tap it again: off. Green = up, orange = down, ring = routed at 0.</p>
<div id=mx role=grid aria-label="Mod matrix"></div>
<div id=rows></div>
<script>var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var AK = '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.', two = function (v) { return [v & 127, v >> 7]; }, nibs = function (b) { return b.flatMap(function (v) { return [v & 15, v >> 4]; }); };
var toHex = function (b) { return b.map(function (x) { return x.toString(16).padStart(2, 0); }).join(''); }, fromHex = function (s) { return (s.match(/../g) || []).map(function (x) { return parseInt(x, 16); }); };
var msg = function (ch, op) {
    var a = [];
    for (var _i = 2; _i < arguments.length; _i++) {
        a[_i - 2] = arguments[_i];
    }
    return __spreadArray(__spreadArray([0xF0, 0x47, ch, op, 0x48], __read(a), false), [0xF7], false);
};
var split = function (b) {
    var e_1, _a;
    var r = [];
    var m = null;
    try {
        for (var b_1 = __values(b), b_1_1 = b_1.next(); !b_1_1.done; b_1_1 = b_1.next()) {
            var x = b_1_1.value;
            if (x == 0xF0)
                m = [];
            if (m)
                m.push(x);
            if (x == 0xF7 && m) {
                r.push(m);
                m = null;
            }
        }
    }
    catch (e_1_1) { e_1 = { error: e_1_1 }; }
    finally {
        try {
            if (b_1_1 && !b_1_1.done && (_a = b_1.return)) _a.call(b_1);
        }
        finally { if (e_1) throw e_1.error; }
    }
    return r;
};
var part = function (ch, op, item, kg, at, n) { return msg.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([ch, op], __read(two(item)), false), [kg], false), __read(two(at)), false), __read(two(n)), false)); };
var put = function (ch, op, item, kg, at, b) { return msg.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray(__spreadArray([ch, op], __read(two(item)), false), [kg], false), __read(two(at)), false), __read(two(b.length)), false), __read(nibs(b)), false)); };
var piece = function (m, n) { var d = m.slice(12, -1); if (d.length != 2 * n)
    throw Error('The answer was cut short'); return Array.from({ length: n }, function (_, i) { return d[2 * i] | d[2 * i + 1] << 4; }); };
var names = function (m) { return Array.from({ length: m[5] | m[6] << 7 }, function (_, k) { return m.slice(7 + 12 * k, 19 + 12 * k).map(function (c) { return AK[c] || ' '; }).join('').trim(); }); };
var SRC = ['Off', 'Mod wheel', 'Bend', 'Aftertouch', 'External', 'Velocity', 'Key', 'LFO 1', 'LFO 2', 'Env 1', 'Env 2', 'Mod wheel, upside down', 'Bend, upside down', 'External, upside down', 'Env 3'];
var SAB = ['', 'WHEEL', 'BEND', 'AFTER', 'EXT', 'VELO', 'KEY', 'LFO1', 'LFO2', 'ENV1', 'ENV2', '-WHEEL', '-BEND', '-EXT', 'ENV3'];
var RT = [['Pitch', 'Vibrato', null, 'k', 0x96], ['Pitch', 'Pitch', 0x57, 'k', 0x9A],
    ['Filter', 'Filter 1', 0x54, 'k', 0x97], ['Filter', 'Filter 2', 0x55, 'k', 0x98], ['Filter', 'Filter 3', 0x56, 'k', 0x99],
    ['Volume', 'Volume 1', 0x4F, 'h', 0x5C], ['Volume', 'Volume 2', 0x50, 'h', 0x5D], ['Volume', 'Volume 3', 0x58, 'k', 0x9B],
    ['Pan', 'Pan 1', 0x4C, 'h', 0x59], ['Pan', 'Pan 2', 0x4D, 'h', 0x5A], ['Pan', 'Pan 3', 0x4E, 'h', 0x5B],
    ['Changes LFO 1', 'LFO 1 speed', 0x51, 'h', 0x5E], ['Changes LFO 1', 'LFO 1 depth', 0x52, 'h', 0x5F], ['Changes LFO 1', 'LFO 1 delay', 0x53, 'h', 0x60]];
var KN = [['Filter', 'Cutoff', 'k', 7, 0, 99], ['Filter', 'Resonance', 'k', 0x95, 0, 15],
    ['LFO 1', 'Wave', 'h', 0x61, 0, 3, 'w'], ['LFO 1', 'Speed', 'h', 0x21, 0, 99], ['LFO 1', 'Depth', 'h', 0x22, 0, 99], ['LFO 1', 'Delay', 'h', 0x23, 0, 99], ['LFO 1', 'Mod wheel', 'h', 0x24, 0, 99],
    ['LFO 2', 'Wave', 'h', 0x62, 0, 3, 'w'], ['LFO 2', 'Speed', 'h', 0x1D, 0, 99], ['LFO 2', 'Depth', 'h', 0x1E, 0, 99], ['LFO 2', 'Delay', 'h', 0x1F, 0, 99]];
var WAVES = ['Triangle', 'Saw', 'Square', 'Random'];
var HP = [0x1D, 70], KP = [[7, 1], [0x95, 7]];
var sgn = function (v) { return v > 127 ? v - 256 : v; }, byte = function (v) { return v & 255; }, lim = function (v, a, b) { return Math.max(a, Math.min(b, v)); };
var $ = function (i) { return document.getElementById(i); }, say = function (t, bad) { $('s').textContent = t; $('s').className = bad ? 'bad' : ''; };
var ch = 0, was = null, now = null, item = 0, busy = 0, want = {}, gen = 0;
var copy = function (o) { return JSON.parse(JSON.stringify(o)); };
var keep = function (k, v) { try {
    return v === undefined ? localStorage[k] : localStorage[k] = v;
}
catch (e) { } };
var line = Promise.resolve();
var ask = function (ms) { return line = line.catch(function () { return 0; }).then(function () { return __awaiter(void 0, void 0, void 0, function () {
    var r, _loop_1, i, r_1, r_1_1, m;
    var e_2, _a;
    return __generator(this, function (_b) {
        switch (_b.label) {
            case 0:
                r = [];
                _loop_1 = function (i) {
                    var p, c, t, a, x, e_3, s;
                    return __generator(this, function (_c) {
                        switch (_c.label) {
                            case 0:
                                p = ms.slice(i, i + 24);
                                c = new AbortController(), t = setTimeout(function () { return c.abort(); }, 15000);
                                a = void 0, x = void 0;
                                _c.label = 1;
                            case 1:
                                _c.trys.push([1, 4, 5, 6]);
                                return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: toHex(p.flat()), signal: c.signal })];
                            case 2:
                                a = _c.sent();
                                return [4, a.text()];
                            case 3:
                                x = _c.sent();
                                return [3, 6];
                            case 4:
                                e_3 = _c.sent();
                                throw Error('The panel is gone');
                            case 5:
                                clearTimeout(t);
                                return [7];
                            case 6:
                                if (!a.ok)
                                    throw Error(x);
                                s = split(fromHex(x));
                                if (s.length != p.length)
                                    throw Error('An answer is missing');
                                r.push.apply(r, __spreadArray([], __read(s), false));
                                return [2];
                        }
                    });
                };
                i = 0;
                _b.label = 1;
            case 1:
                if (!(i < ms.length)) return [3, 4];
                return [5, _loop_1(i)];
            case 2:
                _b.sent();
                _b.label = 3;
            case 3:
                i += 24;
                return [3, 1];
            case 4:
                try {
                    for (r_1 = __values(r), r_1_1 = r_1.next(); !r_1_1.done; r_1_1 = r_1.next()) {
                        m = r_1_1.value;
                        if (m[3] == 0x16 && m[5])
                            throw Error('The S2000 said no. Was the program deleted? Reload the page.');
                    }
                }
                catch (e_2_1) { e_2 = { error: e_2_1 }; }
                finally {
                    try {
                        if (r_1_1 && !r_1_1.done && (_a = r_1.return)) _a.call(r_1);
                    }
                    finally { if (e_2) throw e_2.error; }
                }
                return [2, r];
        }
    });
}); }); };
function readProg(i) {
    return __awaiter(this, void 0, void 0, function () {
        var s, _a, n, q, k, KP_1, KP_1_1, _b, o, c, b, _loop_2, k;
        var e_4, _c;
        return __generator(this, function (_d) {
            switch (_d.label) {
                case 0:
                    s = { h: {}, k: [] };
                    _a = piece;
                    return [4, ask([part(ch, 0x27, i, 0, HP[0], HP[1])])];
                case 1:
                    _a.apply(void 0, [(_d.sent())[0], HP[1]]).forEach(function (v, x) { return s.h[HP[0] + x] = v; });
                    n = s.h[0x2A], q = [];
                    for (k = 0; k < n; k++)
                        try {
                            for (KP_1 = (e_4 = void 0, __values(KP)), KP_1_1 = KP_1.next(); !KP_1_1.done; KP_1_1 = KP_1.next()) {
                                _b = __read(KP_1_1.value, 2), o = _b[0], c = _b[1];
                                q.push(part(ch, 0x29, i, k, o, c));
                            }
                        }
                        catch (e_4_1) { e_4 = { error: e_4_1 }; }
                        finally {
                            try {
                                if (KP_1_1 && !KP_1_1.done && (_c = KP_1.return)) _c.call(KP_1);
                            }
                            finally { if (e_4) throw e_4.error; }
                        }
                    return [4, ask(q)];
                case 2:
                    b = _d.sent();
                    _loop_2 = function (k) {
                        s.k[k] = {};
                        KP.forEach(function (_a, j) {
                            var _b = __read(_a, 2), o = _b[0], c = _b[1];
                            return piece(b[k * KP.length + j], c).forEach(function (v, x) { return s.k[k][o + x] = v; });
                        });
                    };
                    for (k = 0; k < n; k++) {
                        _loop_2(k);
                    }
                    return [2, s];
            }
        });
    });
}
var kgs = function () { var g = +$('g').value; return now.k.map(function (_, i) { return i; }).filter(function (i) { return g < 0 || i == g; }); }, kv = function (s, at) { return s.k[kgs()[0]][at]; };
var srcOf = function (s, r) { return r[2] == null ? 7 : s.h[r[2]]; }, amtOf = function (s, r) { return sgn(r[3] == 'h' ? s.h[r[4]] : kv(s, r[4])); }, knOf = function (s, f) { return f[2] == 'h' ? s.h[f[3]] : kv(s, f[3]); };
function change(c) {
    var out = [], h = function (at, v) { if (now.h[at] !== v) {
        now.h[at] = v;
        out.push(put(ch, 0x28, item, 0, at, [v]));
    } }, k = function (at, v, lo, hi, signed) {
        var e_5, _a;
        var f = function (x) { return signed ? sgn(x) : x; }, d = v - f(kv(now, at));
        if (d)
            try {
                for (var _b = __values(kgs()), _c = _b.next(); !_c.done; _c = _b.next()) {
                    var i = _c.value;
                    var x = byte(lim(f(now.k[i][at]) + d, lo, hi));
                    if (now.k[i][at] !== x) {
                        now.k[i][at] = x;
                        out.push(put(ch, 0x2A, item, i, at, [x]));
                    }
                }
            }
            catch (e_5_1) { e_5 = { error: e_5_1 }; }
            finally {
                try {
                    if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
                }
                finally { if (e_5) throw e_5.error; }
            }
    };
    if (c.t == 's')
        h(RT[c.i][2], c.v);
    else if (c.t == 'a') {
        var r = RT[c.i];
        r[3] == 'h' ? h(r[4], byte(lim(c.v, -50, 50))) : k(r[4], c.v, -50, 50, 1);
    }
    else {
        var f = KN[c.i];
        f[2] == 'h' ? h(f[3], lim(c.v, f[4], f[5])) : k(f[3], c.v, f[4], f[5], 0);
    }
    return out;
}
var undoMsgs = function () {
    var out = [];
    for (var at in was.h)
        if (was.h[at] !== now.h[at])
            out.push(put(ch, 0x28, item, 0, +at, [was.h[at]]));
    was.k.forEach(function (o, i) { for (var at in o)
        if (o[at] !== now.k[i][at])
            out.push(put(ch, 0x2A, item, i, +at, [o[at]])); });
    return out;
};
var gh = '<span></span>' + SAB.slice(1).map(function (t) { return "<span class=t>".concat(t, "</span>"); }).join('');
RT.forEach(function (r, i) { gh += "<span class=d data-r=".concat(i, ">").concat(r[1], "</span>"); for (var s = 1; s < 15; s++)
    gh += "<span class=\"c".concat(r[2] == null && s != 7 ? ' no' : '', "\" role=gridcell data-r=").concat(i, " data-s=").concat(s, " aria-label=\"").concat(SRC[s], " into ").concat(r[1], "\"><i></i></span>"); });
$('mx').innerHTML = gh;
var rh = '', grp = '';
var head = function (g) { if (g != grp) {
    grp = g;
    rh += "<h2>".concat(g, "</h2>");
    if (g == 'Filter')
        rh += '<p class=hint>A filter route is heard when the cutoff is below 99.</p>';
} };
var slider = function (id, lab, lo, hi) { return "<div class=f><label for=".concat(id, ">").concat(lab, "</label><input type=range id=").concat(id, " min=").concat(lo, " max=").concat(hi, " disabled><output></output></div>"); };
var knobsOf = function (g) { return KN.forEach(function (f, i) { if (f[0] == g)
    rh += f[6] == 'w' ? "<div class=r><label for=n".concat(i, ">").concat(f[1], "</label><select id=n").concat(i, " disabled>").concat(WAVES.map(function (w, j) { return "<option value=".concat(j, ">").concat(w, "</option>"); }).join(''), "</select></div>") : slider('n' + i, f[1], f[4], f[5]); }); };
RT.forEach(function (r, i) {
    head(r[0]);
    if (r[0] == 'Filter' && r[1] == 'Filter 1')
        knobsOf('Filter');
    rh += "<div class=r id=w".concat(i, "><label for=s").concat(i, ">").concat(r[1], "</label><select id=s").concat(i, " disabled>").concat(r[2] == null ? '<option value=7>LFO 1, always</option>' : SRC.map(function (t, s) { return "<option value=".concat(s, ">").concat(t, "</option>"); }).join(''), "</select></div>") + slider('a' + i, 'Amount', -50, 50);
});
rh += '<h2>LFO 1</h2><p class=hint>LFO 1 is silent until its Depth or the mod wheel is up.</p>';
knobsOf('LFO 1');
rh += '<h2>LFO 2</h2>';
knobsOf('LFO 2');
$('rows').innerHTML = rh;
var sign = function (v) { return v > 0 ? '+' + v : '' + v; };
function show() {
    if (!now)
        return;
    RT.forEach(function (r, i) {
        var s = srcOf(now, r), a = amtOf(now, r), sl = $('a' + i), se = $('s' + i);
        se.value = s;
        se.disabled = r[2] == null;
        if (want['a' + i] === undefined)
            sl.value = a;
        sl.nextSibling.value = sign(+sl.value);
        sl.disabled = 0;
        sl.parentNode.classList.toggle('new', a != amtOf(was, r) || s != srcOf(was, r));
        $('w' + i).classList.toggle('off', !s || !a);
        sl.parentNode.classList.toggle('off', !s || !a);
        document.querySelectorAll("#mx .c[data-r=\"".concat(i, "\"]")).forEach(function (c) {
            var on = +c.dataset.s == s, e = c.firstChild, px = on && a ? 8 + Math.round(Math.abs(a) / 50 * 12) : 0;
            e.className = on && !a ? 'z' : a < 0 ? 'n' : '';
            e.style.width = e.style.height = px + 'px';
            c.setAttribute('aria-selected', on);
        });
    });
    KN.forEach(function (f, i) { var e = $('n' + i), v = knOf(now, f); if (want['n' + i] === undefined)
        e.value = v; if (e.nextSibling)
        e.nextSibling.value = e.value; e.disabled = 0; (e.closest('.f') || e.parentNode).classList.toggle('new', v != knOf(was, f)); });
    $('u').disabled = !undoMsgs().length;
    for (var q = 0; q < QS.length; q++)
        $('q' + q).disabled = 0;
}
function pump() {
    return __awaiter(this, void 0, void 0, function () {
        var mine, w, c, before, m, e_6, e_7;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    if (busy)
                        return [2];
                    busy = 1;
                    mine = gen;
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 9, 10, 11]);
                    w = void 0;
                    _a.label = 2;
                case 2:
                    if (!(mine == gen && (w = Object.keys(want)[0]) !== undefined)) return [3, 8];
                    c = want[w], before = copy(now), m = change(c);
                    if (!m.length) return [3, 6];
                    _a.label = 3;
                case 3:
                    _a.trys.push([3, 5, , 6]);
                    return [4, ask(m)];
                case 4:
                    _a.sent();
                    return [3, 6];
                case 5:
                    e_6 = _a.sent();
                    now = before;
                    throw e_6;
                case 6:
                    if (want[w] === c)
                        delete want[w];
                    if (mine == gen)
                        show();
                    _a.label = 7;
                case 7: return [3, 2];
                case 8:
                    if (mine == gen && was)
                        say('You hear it on the next note. Nothing is saved to disk.');
                    return [3, 11];
                case 9:
                    e_7 = _a.sent();
                    if (mine == gen) {
                        want = {};
                        say(e_7.message, 1);
                        openProg(1);
                    }
                    return [3, 11];
                case 10:
                    busy = 0;
                    if (Object.keys(want).length)
                        pump();
                    return [7];
                case 11: return [2];
            }
        });
    });
}
var go = function (w, c) { want[w] = c; pump(); };
RT.forEach(function (r, i) { $('s' + i).onchange = function () { return go('s' + i, { t: 's', i: i, v: +$('s' + i).value }); }; $('a' + i).oninput = function () { var v = +$('a' + i).value; $('a' + i).nextSibling.value = sign(v); go('a' + i, { t: 'a', i: i, v: v }); }; });
KN.forEach(function (f, i) { var e = $('n' + i); e[f[6] == 'w' ? 'onchange' : 'oninput'] = function () { if (e.nextSibling)
    e.nextSibling.value = e.value; go('n' + i, { t: 'n', i: i, v: +e.value }); }; });
var route = function (i, s, a) { var r = RT[i]; if (r[2] != null)
    want['s' + i] = { t: 's', i: i, v: s }; if (a !== undefined)
    want['a' + i] = { t: 'a', i: i, v: a }; pump(); };
$('mx').onclick = function (e) {
    var c = e.target.closest('.c'), d = e.target.closest('.d');
    if (d) {
        $('w' + d.dataset.r).scrollIntoView({ behavior: 'smooth', block: 'center' });
        return;
    }
    if (!c || !now || c.classList.contains('no'))
        return;
    var i = +c.dataset.r, s = +c.dataset.s, r = RT[i], a = amtOf(now, r);
    if (r[2] == null) {
        route(i, 7, a ? 0 : 25);
        return;
    }
    if (srcOf(now, r) == s) {
        route(i, 0);
        return;
    }
    route(i, s, a ? undefined : 25);
};
var QS = [function () { route(3, 8, -30); if (knOf(now, KN[8]) < 20)
        go('n8', { t: 'n', i: 8, v: 55 }); if (knOf(now, KN[9]) < 60)
        go('n9', { t: 'n', i: 9, v: 99 }); if (knOf(now, KN[0]) > 85)
        go('n0', { t: 'n', i: 0, v: 70 }); },
    function () { route(2, 1, 40); if (knOf(now, KN[0]) > 70)
        go('n0', { t: 'n', i: 0, v: 50 }); },
    function () { route(8, 8, 50); if (knOf(now, KN[8]) < 20)
        go('n8', { t: 'n', i: 8, v: 35 }); if (knOf(now, KN[9]) < 60)
        go('n9', { t: 'n', i: 9, v: 99 }); },
    function () { setKn(7, 0); setKn(8, 10); setKn(9, 99); route(8, 8, 50); route(1, 8, -4); },
    function () { setKn(2, 0); setKn(3, 72); setKn(4, 35); route(0, 7, 8); setKn(7, 3); setKn(8, 30); setKn(9, 99); route(8, 8, 30); route(5, 8, 10); },
    function () { setKn(7, 0); setKn(8, 14); setKn(9, 99); route(8, 8, 50); route(3, 8, 25); route(5, 8, 15); },
    function () { setKn(7, 0); setKn(8, 4); setKn(9, 99); route(1, 8, 5); route(3, 8, 20); route(8, 8, 25); }];
function setKn(i, v) { go('n' + i, { t: 'n', i: i, v: v }); }
QS.forEach(function (f, q) { return $('q' + q).onclick = function () { if (now)
    f(); }; });
function openProg(quiet) {
    return __awaiter(this, void 0, void 0, function () {
        var mine, s, e_8;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    mine = ++gen;
                    want = {};
                    item = +$('p').value;
                    keep('prog', $('p').selectedOptions[0].text);
                    document.querySelectorAll('#rows input,#rows select,.quick button').forEach(function (e) { return e.disabled = 1; });
                    $('u').disabled = $('g').disabled = 1;
                    if (!quiet)
                        say('Reading the routes...');
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 3, , 4]);
                    return [4, readProg(item)];
                case 2:
                    s = _b.sent();
                    if (mine != gen)
                        return [2];
                    if (!s.k.length)
                        throw Error('This program has no keygroups.');
                    was = s;
                    now = copy(s);
                    (_a = $('g')).replaceChildren.apply(_a, __spreadArray([new Option(s.k.length > 1 ? "All ".concat(s.k.length, " keygroups") : '1 keygroup', -1)], __read((s.k.length > 1 ? s.k.map(function (_, i) { return new Option('Only keygroup ' + (i + 1), i); }) : [])), false));
                    $('g').disabled = s.k.length < 2;
                    show();
                    if (!quiet)
                        say('Select the same program on the S2000 to hear it. The keys below play it.');
                    return [3, 4];
                case 3:
                    e_8 = _b.sent();
                    if (mine == gen)
                        say(e_8.message, 1);
                    return [3, 4];
                case 4: return [2];
            }
        });
    });
}
$('p').onchange = function () { return openProg(); };
$('g').onchange = function () { return show(); };
$('u').onclick = function () { return __awaiter(void 0, void 0, void 0, function () { var m, e_9; return __generator(this, function (_a) {
    switch (_a.label) {
        case 0:
            want = {};
            m = undoMsgs();
            $('u').disabled = 1;
            _a.label = 1;
        case 1:
            _a.trys.push([1, 3, , 4]);
            return [4, ask(m)];
        case 2:
            _a.sent();
            now = copy(was);
            show();
            say('Back to how it was.');
            return [3, 4];
        case 3:
            e_9 = _a.sent();
            say(e_9.message, 1);
            openProg(1);
            return [3, 4];
        case 4: return [2];
    }
}); }); };
function start() {
    return __awaiter(this, void 0, void 0, function () {
        var a, e_10, l, no_1, k, e_11;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    _b.trys.push([0, 6, , 7]);
                    a = void 0;
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 3, , 4]);
                    return [4, ask([msg(ch, 2)])];
                case 2:
                    a = _b.sent();
                    return [3, 4];
                case 3:
                    e_10 = _b.sent();
                    throw /No answer/.test(e_10.message) ? Error('The S2000 is there, but SysEx gets no answer. Set its exclusive channel to 1 in GLOBAL.') : e_10;
                case 4:
                    l = names(a[0]);
                    if (!l.length)
                        throw Error('No programs in memory yet. Load a sound first.');
                    return [4, ask(l.map(function (_, i) { return part(ch, 0x27, i, 0, 15, 1); }))];
                case 5:
                    no_1 = (_b.sent()).map(function (m) { return piece(m, 1)[0] + 1; });
                    (_a = $('p')).replaceChildren.apply(_a, __spreadArray([], __read(l.map(function (n, i) { return new Option(no_1[i] + '  ' + n, i); })), false));
                    k = __spreadArray([], __read($('p').options), false).findIndex(function (o) { return o.text == keep('prog'); });
                    $('p').value = Math.max(0, k);
                    $('p').disabled = 0;
                    openProg();
                    return [3, 7];
                case 6:
                    e_11 = _b.sent();
                    say(e_11.message + ' Trying again.', 1);
                    setTimeout(start, 3000);
                    return [3, 7];
                case 7: return [2];
            }
        });
    });
}
var ws;
var held = {}, mc = function () { return Math.max(0, Math.min(15, +(keep('ch') || 0))); }, tx = function (s, n, v) { if (ws && ws.readyState == 1)
    ws.send(new Uint8Array([s | mc(), n, v])); };
(function wsgo() { try {
    ws = new WebSocket('ws://' + location.hostname + ':81/');
    ws.onclose = function () { return setTimeout(wsgo, 1500); };
}
catch (e) { } })();
var kb = document.createElement('div');
kb.id = 'k';
document.body.append(kb);
['C', 'D', 'E', 'F', 'G', 'A', 'B', 'C'].forEach(function (t, i) {
    var b = document.createElement('button'), n = 48 + [0, 2, 4, 5, 7, 9, 11, 12][i];
    b.textContent = t;
    kb.append(b);
    var off = function () { if (held[i]) {
        held[i] = 0;
        tx(0x80, n, 0);
        b.classList.remove('d');
    } };
    b.onpointerdown = function (e) { e.preventDefault(); b.setPointerCapture(e.pointerId); held[i] = 1; tx(0x90, n, 100); b.classList.add('d'); };
    b.onpointerup = b.onpointercancel = off;
    addEventListener('blur', off);
});
kb.oncontextmenu = function (e) { return e.preventDefault(); };
start();
</script><script src=/rs.js></script></html>
)WMODS";
static const char WEB_ANALOG[] PROGMEM = R"WANAL(<!doctype html><html lang=en><meta charset=utf-8><script>window.__CSSV=[["body",{"--print":"#121315"}]];window.__TA=["body",".k",".h","#keys button"];window.__GF=[["#r1","",[0.8,1.5,1.25,1.05],0],["#r2","",[1,1,1.55,1.1,1.15],0]];(function () {
    var W = window, D = document, O = Object;
    function def(o, n, v) { if (o && !(n in o))
        try {
            O.defineProperty(o, n, { value: v, writable: true, configurable: true });
        }
        catch (e) {
            o[n] = v;
        } }
    function each(list, f) { for (var i = 0; i < list.length; i++)
        f(list[i], i); }
    var oldOne = !(W.CSS && CSS.supports && CSS.supports('display', 'grid')), told = {}, nTold = 0;
    var tell = function (s) { if (told[s] || nTold > 15)
        return; told[s] = 1; nTold++; try {
        var x = new XMLHttpRequest();
        x.open('POST', '/jserr', true);
        x.setRequestHeader('Content-Type', 'text/plain');
        x.send(location.pathname + ' | ' + s);
    }
    catch (e) { } };
    if (oldOne) {
        W.addEventListener('error', function (e) { tell((e.message || 'error') + ' @' + (e.lineno || '?') + ':' + (e.colno || '?') + (e.error && e.error.stack ? ' | ' + String(e.error.stack).slice(0, 300) : '')); }, true);
        W.addEventListener('load', function () { tell('loaded, ' + innerWidth + 'x' + innerHeight + ' ' + navigator.userAgent); setTimeout(function () { tell('after 8 s: ' + String(D.body && D.body.innerText || '').replace(/\s+/g, ' ').slice(0, 160)); }, 8000); });
        W.__tell = tell;
    }
    if (typeof W.Symbol != 'function') {
        var sid = 0;
        W.Symbol = function (d) { return '@@' + (d || '') + '@' + sid++; };
        W.Symbol.iterator = '@@iterator';
    }
    var IT = W.Symbol.iterator;
    function arrIter() { var a = this, i = 0, it = { next: function () { return i < a.length ? { value: a[i++], done: false } : { value: void 0, done: true }; } }; it[IT] = function () { return this; }; return it; }
    each([Array, String, W.NodeList, W.HTMLCollection, W.Int8Array, W.Uint8Array, W.Uint8ClampedArray, W.Int16Array, W.Uint16Array, W.Int32Array, W.Uint32Array, W.Float32Array, W.Float64Array], function (C) { if (C)
        def(C.prototype, IT, arrIter); });
    function Coll(kind) {
        function C(src) { this._k = []; this._v = []; var self = this; if (src)
            Array.from(src).forEach(function (x) { kind ? self.add(x) : self.set(x[0], x[1]); }); }
        var P = C.prototype;
        P._i = function (k) { for (var i = 0; i < this._k.length; i++)
            if (this._k[i] === k || (k !== k && this._k[i] !== this._k[i]))
                return i; return -1; };
        P.has = function (k) { return this._i(k) >= 0; };
        P.get = function (k) { var i = this._i(k); return i < 0 ? void 0 : this._v[i]; };
        P.set = function (k, v) { var i = this._i(k); if (i < 0) {
            this._k.push(k);
            this._v.push(v);
        }
        else
            this._v[i] = v; return this; };
        P.add = function (k) { return this.set(k, k); };
        P['delete'] = function (k) { var i = this._i(k); if (i < 0)
            return false; this._k.splice(i, 1); this._v.splice(i, 1); return true; };
        P.clear = function () { this._k = []; this._v = []; };
        P.forEach = function (f, t) { for (var i = 0; i < this._k.length; i++)
            f.call(t, this._v[i], this._k[i], this); };
        O.defineProperty(P, 'size', { get: function () { return this._k.length; } });
        P.keys = function () { return arrIter.call(this._k.slice()); };
        P.values = function () { return arrIter.call(this._v.slice()); };
        P.entries = function () { var k = this._k, v = this._v; return arrIter.call(k.map(function (x, i) { return kind ? [x, x] : [x, v[i]]; })); };
        P[IT] = kind ? P.values : P.entries;
        return C;
    }
    if (!W.Map)
        W.Map = Coll(0);
    if (!W.Set)
        W.Set = Coll(1);
    if (!W.Promise) {
        var MO = W.MutationObserver || W.WebKitMutationObserver, later;
        if (MO) {
            var q = [], tick = D.createTextNode(''), flip = 0;
            new MO(function () { var a = q; q = []; for (var i = 0; i < a.length; i++)
                a[i](); }).observe(tick, { characterData: true });
            later = function (f) { q.push(f); if (q.length == 1)
                tick.data = (flip ^= 1) ? 'a' : 'b'; };
        }
        else
            later = function (f) { setTimeout(f, 0); };
        var Pr = function (run) {
            var self = this;
            self._s = 0;
            self._q = [];
            function settle(s, v) {
                if (self._s)
                    return;
                if (s == 1 && v && (typeof v == 'object' || typeof v == 'function')) {
                    var t;
                    try {
                        t = v.then;
                    }
                    catch (e) {
                        return settle(2, e);
                    }
                    if (typeof t == 'function') {
                        var done = 0;
                        try {
                            t.call(v, function (x) { if (!done++)
                                settle(1, x); }, function (x) { if (!done++)
                                settle(2, x); });
                        }
                        catch (e) {
                            if (!done++)
                                settle(2, e);
                        }
                        return;
                    }
                }
                self._s = s;
                self._v = v;
                var q = self._q;
                self._q = [];
                if (s == 2 && W.__tell)
                    setTimeout(function () { if (!self._h)
                        W.__tell('promise failed: ' + (v && (v.stack || v.message) || v)); }, 0);
                each(q, function (h) { later(h); });
            }
            try {
                run(function (v) { settle(1, v); }, function (e) { settle(2, e); });
            }
            catch (e) {
                settle(2, e);
            }
        };
        Pr.prototype.then = function (ok, no) {
            var self = this;
            self._h = 1;
            return new Pr(function (res, rej) {
                function h() { var f = self._s == 1 ? ok : no; if (typeof f != 'function')
                    return (self._s == 1 ? res : rej)(self._v); try {
                    res(f(self._v));
                }
                catch (e) {
                    rej(e);
                } }
                if (self._s)
                    later(h);
                else
                    self._q.push(h);
            });
        };
        Pr.prototype['catch'] = function (no) { return this.then(null, no); };
        Pr.prototype['finally'] = function (f) { return this.then(function (v) { f(); return v; }, function (e) { f(); throw e; }); };
        Pr.resolve = function (v) { return v instanceof Pr ? v : new Pr(function (r) { r(v); }); };
        Pr.reject = function (e) { return new Pr(function (r, j) { j(e); }); };
        Pr.all = function (a) { a = Array.from(a); return new Pr(function (res, rej) { var out = [], n = a.length; if (!n)
            res(out); each(a, function (p, i) { Pr.resolve(p).then(function (v) { out[i] = v; if (!--n)
            res(out); }, rej); }); }); };
        Pr.race = function (a) { return new Pr(function (res, rej) { each(Array.from(a), function (p) { Pr.resolve(p).then(res, rej); }); }); };
        W.Promise = Pr;
    }
    def(Array, 'from', function (x, f, t) { var a = []; if (x == null)
        return a; if ((typeof x[IT] == 'function' || typeof x.next == 'function') && !(x.length >= 0)) {
        var it = typeof x[IT] == 'function' ? x[IT]() : x, s;
        while (!(s = it.next()).done)
            a.push(s.value);
    }
    else
        for (var i = 0; i < x.length; i++)
            a.push(x[i]); return f ? a.map(f, t) : a; });
    def(Array, 'of', function () { return Array.prototype.slice.call(arguments); });
    var AP = Array.prototype;
    def(AP, 'includes', function (x, s) { for (var i = s || 0; i < this.length; i++)
        if (this[i] === x || (x !== x && this[i] !== this[i]))
            return true; return false; });
    def(AP, 'find', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findIndex', function (f, t) { for (var i = 0; i < this.length; i++)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'findLast', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return this[i]; });
    def(AP, 'findLastIndex', function (f, t) { for (var i = this.length - 1; i >= 0; i--)
        if (f.call(t, this[i], i, this))
            return i; return -1; });
    def(AP, 'fill', function (v, s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); for (var i = s; i < e; i++)
        this[i] = v; return this; });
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
    def(SP, 'repeat', function (n) { var o = ''; for (var i = 0; i < n; i++)
        o += this; return o; });
    def(SP, 'padStart', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s = f.slice(0, n - s.length) + s; return s; });
    def(SP, 'padEnd', function (n, f) { var s = String(this); f = f == null ? ' ' : String(f); while (s.length < n && f)
        s += f.slice(0, n - s.length); return s; });
    def(SP, 'trimStart', function () { return this.replace(/^\s+/, ''); });
    def(SP, 'trimEnd', function () { return this.replace(/\s+$/, ''); });
    def(SP, 'replaceAll', function (a, b) { return a instanceof RegExp ? this.replace(a, b) : this.split(a).join(b); });
    def(SP, 'at', function (i) { i = Math.trunc(i) || 0; return this.charAt(i < 0 ? this.length + i : i) || void 0; });
    def(SP, 'codePointAt', SP.charCodeAt);
    def(Number, 'isFinite', function (x) { return typeof x == 'number' && isFinite(x); });
    def(Number, 'isNaN', function (x) { return x !== x; });
    def(Number, 'isInteger', function (x) { return typeof x == 'number' && isFinite(x) && Math.floor(x) === x; });
    def(Number, 'EPSILON', Math.pow(2, -52));
    def(Number, 'parseFloat', parseFloat);
    def(Number, 'parseInt', parseInt);
    def(Math, 'trunc', function (x) { return x < 0 ? Math.ceil(x) : Math.floor(x); });
    def(Math, 'sign', function (x) { x = +x; return x > 0 ? 1 : x < 0 ? -1 : x; });
    def(Math, 'log2', function (x) { return Math.log(x) / Math.LN2; });
    def(Math, 'log10', function (x) { return Math.log(x) / Math.LN10; });
    def(Math, 'log1p', function (x) { return Math.log(1 + x); });
    def(Math, 'expm1', function (x) { return Math.exp(x) - 1; });
    def(Math, 'cbrt', function (x) { return x < 0 ? -Math.pow(-x, 1 / 3) : Math.pow(x, 1 / 3); });
    def(Math, 'hypot', function () { var s = 0; for (var i = 0; i < arguments.length; i++)
        s += arguments[i] * arguments[i]; return Math.sqrt(s); });
    def(Math, 'tanh', function (x) { if (x > 20)
        return 1; if (x < -20)
        return -1; var a = Math.exp(2 * x); return (a - 1) / (a + 1); });
    def(Math, 'sinh', function (x) { return (Math.exp(x) - Math.exp(-x)) / 2; });
    def(Math, 'cosh', function (x) { return (Math.exp(x) + Math.exp(-x)) / 2; });
    def(Math, 'fround', function (x) { return new Float32Array([x])[0]; });
    def(Math, 'clz32', function (x) { x >>>= 0; return x ? 31 - Math.floor(Math.log(x) / Math.LN2) : 32; });
    def(O, 'assign', function (t) { for (var i = 1; i < arguments.length; i++) {
        var s = arguments[i];
        if (s)
            for (var k in s)
                if (O.prototype.hasOwnProperty.call(s, k))
                    t[k] = s[k];
    } return t; });
    def(O, 'entries', function (o) { return O.keys(o).map(function (k) { return [k, o[k]]; }); });
    def(O, 'values', function (o) { return O.keys(o).map(function (k) { return o[k]; }); });
    def(O, 'fromEntries', function (a) { var o = {}; Array.from(a).forEach(function (e) { o[e[0]] = e[1]; }); return o; });
    def(O, 'is', function (a, b) { return a === b ? a !== 0 || 1 / a === 1 / b : a !== a && b !== b; });
    each(['Int8Array', 'Uint8Array', 'Uint8ClampedArray', 'Int16Array', 'Uint16Array', 'Int32Array', 'Uint32Array', 'Float32Array', 'Float64Array'], function (n) {
        var C = W[n];
        if (!C)
            return;
        var P = C.prototype;
        def(P, 'slice', function (s, e) { var n = this.length; s = s == null ? 0 : s < 0 ? Math.max(n + s, 0) : Math.min(s, n); e = e == null ? n : e < 0 ? Math.max(n + e, 0) : Math.min(e, n); return new C(this.subarray(s, Math.max(s, e))); });
        def(P, 'map', function (f, t) { var o = new C(this.length); for (var i = 0; i < this.length; i++)
            o[i] = f.call(t, this[i], i, this); return o; });
        def(P, 'filter', function (f, t) { return new C(AP.filter.call(this, f, t)); });
        each(['fill', 'forEach', 'indexOf', 'lastIndexOf', 'join', 'reduce', 'reduceRight', 'every', 'some', 'find', 'findIndex', 'includes', 'reverse'], function (m) { def(P, m, AP[m]); });
        def(P, 'sort', function (f) { var a = AP.slice.call(this).sort(f || function (x, y) { return x - y; }); this.set(a); return this; });
        def(C, 'from', function (x, f, t) { return new C(Array.from(x, f, t)); });
        def(C, 'of', function () { return new C(AP.slice.call(arguments)); });
    });
    if (W.ArrayBuffer)
        def(ArrayBuffer.prototype, 'slice', function (s, e) { return new Uint8Array(this).slice(s, e).buffer; });
    var EP = W.Element && Element.prototype;
    def(EP, 'matches', EP.webkitMatchesSelector || EP.msMatchesSelector);
    def(EP, 'closest', function (s) { for (var e = this; e && e.nodeType == 1; e = e.parentNode)
        if (e.matches(s))
            return e; return null; });
    def(EP, 'remove', function () { if (this.parentNode)
        this.parentNode.removeChild(this); });
    def(EP, 'toggleAttribute', function (n, f) { if (f === void 0)
        f = !this.hasAttribute(n); if (f)
        this.setAttribute(n, '');
    else
        this.removeAttribute(n); return f; });
    function nodes(a) { var f = D.createDocumentFragment(); each(a, function (x) { f.appendChild(x && typeof x == 'object' ? x : D.createTextNode(String(x))); }); return f; }
    def(EP, 'append', function () { this.appendChild(nodes(arguments)); });
    def(EP, 'prepend', function () { this.insertBefore(nodes(arguments), this.firstChild); });
    def(EP, 'replaceWith', function () { if (this.parentNode)
        this.parentNode.replaceChild(nodes(arguments), this); });
    def(EP, 'before', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this); });
    def(EP, 'after', function () { if (this.parentNode)
        this.parentNode.insertBefore(nodes(arguments), this.nextSibling); });
    def(EP, 'replaceChildren', function () { while (this.firstChild)
        this.removeChild(this.firstChild); this.appendChild(nodes(arguments)); });
    def(EP, 'scrollTo', function (x, y) { if (typeof x == 'object') {
        if (x.left != null)
            this.scrollLeft = x.left;
        if (x.top != null)
            this.scrollTop = x.top;
    }
    else {
        this.scrollLeft = x;
        this.scrollTop = y;
    } });
    def(EP, 'scrollBy', function (x, y) { if (typeof x == 'object') {
        this.scrollLeft += x.left || 0;
        this.scrollTop += x.top || 0;
    }
    else {
        this.scrollLeft += x;
        this.scrollTop += y;
    } });
    if (W.NodeList)
        def(NodeList.prototype, 'forEach', AP.forEach);
    if (W.DOMTokenList)
        def(DOMTokenList.prototype, 'replace', function (a, b) { if (!this.contains(a))
            return false; this.remove(a); this.add(b); return true; });
    if (EP && D.documentElement.getBoundingClientRect().x == null) {
        var rect = EP.getBoundingClientRect;
        EP.getBoundingClientRect = function () { var r = rect.call(this); if (r.x != null)
            return r; return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height, x: r.left, y: r.top }; };
    }
    if (!('scrollBehavior' in D.documentElement.style)) {
        var wst = W.scrollTo;
        W.scrollTo = function (x, y) { if (x && typeof x == 'object')
            return wst.call(W, x.left != null ? x.left : W.pageXOffset, x.top != null ? x.top : W.pageYOffset); return wst.apply(W, arguments); };
    }
    if (!W.requestAnimationFrame) {
        W.requestAnimationFrame = W.webkitRequestAnimationFrame || function (f) { return setTimeout(function () { f(Date.now()); }, 16); };
        W.cancelAnimationFrame = W.webkitCancelAnimationFrame || clearTimeout;
    }
    if (!W.performance)
        W.performance = {};
    def(W.performance, 'now', function () { return Date.now(); });
    if (!('scrollingElement' in D))
        def(D, 'scrollingElement', D.documentElement);
    if (W.HTMLCanvasElement)
        def(HTMLCanvasElement.prototype, 'toBlob', function (f, t, q) { var u = this.toDataURL(t, q), b = atob(u.split(',')[1]), a = new Uint8Array(b.length); for (var i = 0; i < b.length; i++)
            a[i] = b.charCodeAt(i); setTimeout(function () { f(new Blob([a], { type: t || 'image/png' })); }); });
    if (W.CanvasRenderingContext2D)
        def(CanvasRenderingContext2D.prototype, 'ellipse', function (x, y, rx, ry, rot, a0, a1, ccw) { this.save(); this.translate(x, y); this.rotate(rot); this.scale(rx, ry); this.arc(0, 0, 1, a0, a1, ccw); this.restore(); });
    var CS = W.CSSStyleDeclaration && CSSStyleDeclaration.prototype, probe = D.createElement('i').style;
    each(['transform', 'transformOrigin', 'animation', 'userSelect', 'filter', 'transition', 'backfaceVisibility'], function (n) {
        var w = 'webkit' + n[0].toUpperCase() + n.slice(1);
        if (n in probe || !(w in probe))
            return;
        try {
            O.defineProperty(CS, n, { get: function () { return this[w]; }, set: function (v) { this[w] = typeof v == 'string' ? v.replace(/(^|[^-])transform\b/g, '$1-webkit-transform') : v; }, configurable: true });
        }
        catch (e) { }
    });
    if (CS) {
        var sp = CS.setProperty, gp = CS.getPropertyValue;
        var hyph = function (n) { var c = n.replace(/-(\w)/g, function (m, x) { return x.toUpperCase(); }); return !(c in probe) && ('webkit' + c[0].toUpperCase() + c.slice(1)) in probe ? '-webkit-' + n : n; };
        var VARS = 'CSS' in W && CSS.supports && CSS.supports('--a', '0');
        var DYN = {};
        var look = function (el, name) {
            if (DYN[name] != null)
                return DYN[name];
            var v = null;
            each(W.__CSSV || [], function (d) { var s = d[0], t = /^(:root|html)/.test(s) ? D.documentElement : D.body; if (d[1][name] != null && t && (el === t || t.contains(el)) && t.matches(s.replace(/^:root/, 'html')))
                v = d[1][name]; });
            return v == null ? '' : v.replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { var r = look(el, n); return r || (fb || '').trim(); });
        };
        var restyle = function () {
            var st = D.getElementById('__dynvars');
            if (!st) {
                st = D.createElement('style');
                st.id = '__dynvars';
                (D.head || D.documentElement).appendChild(st);
            }
            var css = '';
            each(W.__CSSR || [], function (r) { css += r[0] + '{' + r[1].map(function (d) { return hyph(d[0]) + ':' + d[1].replace(/var\((--[\w-]+)(?:,([^)]*))?\)/g, function (m, n, fb) { return look(D.body, n) || (fb || '').trim(); }); }).join(';') + '}'; });
            st.textContent = css;
        };
        if (!VARS) {
            CS.setProperty = function (n, v, p) { if (n.slice(0, 2) == '--') {
                if (D.body && (this === D.body.style || this === D.documentElement.style)) {
                    DYN[n] = String(v);
                    restyle();
                }
                return;
            } return sp.call(this, hyph(n), v, p); };
            CS.removeProperty = (function (rp) { return function (n) { if (n.slice(0, 2) == '--') {
                delete DYN[n];
                restyle();
                return '';
            } return rp.call(this, hyph(n)); }; })(CS.removeProperty);
            CS.getPropertyValue = function (n) { if (n.slice(0, 2) == '--')
                return this.__el ? look(this.__el, n) : ''; return gp.call(this, hyph(n)); };
            var gcs = W.getComputedStyle;
            W.getComputedStyle = function (el, ps) { var s = gcs.call(W, el, ps); try {
                s.__el = el;
            }
            catch (e) { } return s; };
            if (W.MutationObserver)
                D.addEventListener('DOMContentLoaded', function () { new MutationObserver(restyle).observe(D.body, { attributes: true }); });
        }
    }
    if (W.__AR && !(W.CSS && CSS.supports && CSS.supports('aspect-ratio', '1'))) {
        var arBusy = 0, arFix = function () { arBusy = 0; each(W.__AR, function (a) { each(D.querySelectorAll(a[0]), function (el) { var w = el.offsetWidth; if (w)
            el.style.height = (w / a[1]) + 'px'; }); }); };
        var arSoon = function () { if (!arBusy) {
            arBusy = 1;
            (W.requestAnimationFrame || setTimeout)(arFix);
        } };
        W.addEventListener('resize', arSoon);
        W.addEventListener('orientationchange', arSoon);
        W.addEventListener('load', arSoon);
        D.addEventListener('DOMContentLoaded', function () { arFix(); if (W.MutationObserver)
            new MutationObserver(arSoon).observe(D.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t', 'data-theme'] }); });
    }
    if (W.__GF && !(W.CSS && CSS.supports && CSS.supports('display', 'grid'))) {
        var gfBusy = 0, gfFix = function () {
            gfBusy = 0;
            each(W.__GF, function (g) {
                if (g[1] && !(W.matchMedia && matchMedia(g[1]).matches))
                    return;
                var N = g[2].length, gap = g[3];
                each(D.querySelectorAll(g[0]), function (box) {
                    var kids = [].filter.call(box.children, function (k) { return k.nodeType == 1; });
                    each(kids, function (k) { if (k.__gfw) {
                        k.style.width = '';
                        k.__gfw = 0;
                    } });
                    var need = [], any = false, i;
                    for (i = 0; i < N; i++)
                        need[i] = 0;
                    each(kids, function (k, j) { if (!k.offsetWidth)
                        return; var over = k.scrollWidth - k.clientWidth; if (over > 1) {
                        any = true;
                        need[j % N] = Math.max(need[j % N], k.offsetWidth + over);
                    } });
                    if (!any)
                        return;
                    var avail = box.clientWidth - gap * (N - 1), fixed = [], w = [], again = true;
                    while (again) {
                        again = false;
                        var left = avail, fr = 0;
                        for (i = 0; i < N; i++)
                            if (fixed[i])
                                left -= need[i];
                            else
                                fr += g[2][i];
                        for (i = 0; i < N; i++)
                            if (!fixed[i]) {
                                w[i] = left * g[2][i] / fr;
                                if (need[i] > w[i]) {
                                    fixed[i] = true;
                                    again = true;
                                }
                            }
                            else
                                w[i] = need[i];
                    }
                    each(kids, function (k, j) { k.style.width = w[j % N] + 'px'; k.__gfw = 1; });
                });
            });
        };
        var gfSoon = function () { if (!gfBusy) {
            gfBusy = 1;
            (W.requestAnimationFrame || setTimeout)(gfFix);
        } };
        W.addEventListener('resize', gfSoon);
        W.addEventListener('orientationchange', gfSoon);
        W.addEventListener('load', gfSoon);
        D.addEventListener('DOMContentLoaded', function () { gfFix(); if (W.MutationObserver)
            new MutationObserver(gfSoon).observe(D.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ['class', 'hidden', 'data-t'] }); });
    }
    var opts = false;
    try {
        var o = O.defineProperty({}, 'passive', { get: function () { opts = true; } });
        W.addEventListener('x', null, o);
        W.removeEventListener('x', null, o);
    }
    catch (e) { }
    var targets = [W.EventTarget && EventTarget.prototype, W.Node && Node.prototype, W.Window && Window.prototype, W.XMLHttpRequest && XMLHttpRequest.prototype, W.WebSocket && WebSocket.prototype, W.AudioNode && AudioNode.prototype];
    var PTR = /^(pointer|gotpointer|lostpointer)/;
    each(targets, function (P) {
        if (!P || !O.prototype.hasOwnProperty.call(P, 'addEventListener'))
            return;
        var add = P.addEventListener, rem = P.removeEventListener;
        P.addEventListener = function (t, f, o) {
            if (PTR.test(t) && f)
                this.__pl = 1;
            if (opts || typeof o != 'object' || !o)
                return add.call(this, t, f, o);
            var g = f;
            if (o.once && f) {
                var self = this;
                g = function (e) { rem.call(self, t, g, !!o.capture); return typeof f == 'function' ? f.call(this, e) : f.handleEvent(e); };
                f.__once = g;
            }
            return add.call(this, t, g, !!o.capture);
        };
        P.removeEventListener = function (t, f, o) { return rem.call(this, t, (f && f.__once) || f, typeof o == 'object' && o ? !!o.capture : o); };
    });
    if (W.KeyboardEvent && !('key' in KeyboardEvent.prototype) && !('key' in D.createEvent('KeyboardEvent'))) {
        var NAMES = { 8: 'Backspace', 9: 'Tab', 13: 'Enter', 16: 'Shift', 17: 'Control', 18: 'Alt', 20: 'CapsLock', 27: 'Escape', 32: ' ', 33: 'PageUp', 34: 'PageDown', 35: 'End', 36: 'Home', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 45: 'Insert', 46: 'Delete', 91: 'Meta', 106: '*', 107: '+', 109: '-', 110: '.', 111: '/', 186: ';', 187: '=', 188: ',', 189: '-', 190: '.', 191: '/', 192: '`', 219: '[', 220: '\\', 221: ']', 222: "'" };
        var SHIFTED = { 48: ')', 49: '!', 50: '@', 51: '#', 52: '$', 53: '%', 54: '^', 55: '&', 56: '*', 57: '(', 186: ':', 187: '+', 188: '<', 189: '_', 190: '>', 191: '?', 192: '~', 219: '{', 220: '|', 221: '}', 222: '"' };
        O.defineProperty(KeyboardEvent.prototype, 'key', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (this.type == 'keypress')
                    return c == 13 ? 'Enter' : String.fromCharCode(c);
                if (this.shiftKey && SHIFTED[c])
                    return SHIFTED[c];
                if (c >= 65 && c <= 90) {
                    var l = String.fromCharCode(c);
                    return this.shiftKey ? l : l.toLowerCase();
                }
                if (c >= 48 && c <= 57)
                    return String.fromCharCode(c);
                if (c >= 96 && c <= 105)
                    return String.fromCharCode(c - 48);
                if (c >= 112 && c <= 123)
                    return 'F' + (c - 111);
                return NAMES[c] || 'Unidentified';
            } });
        O.defineProperty(KeyboardEvent.prototype, 'code', { configurable: true, get: function () {
                var c = this.keyCode || this.which;
                if (c >= 65 && c <= 90)
                    return 'Key' + String.fromCharCode(c);
                if (c >= 48 && c <= 57)
                    return 'Digit' + (c - 48);
                if (c >= 96 && c <= 105)
                    return 'Numpad' + (c - 96);
                return { 32: 'Space', 13: 'Enter', 27: 'Escape', 8: 'Backspace', 9: 'Tab', 37: 'ArrowLeft', 38: 'ArrowUp', 39: 'ArrowRight', 40: 'ArrowDown', 16: 'ShiftLeft', 17: 'ControlLeft', 18: 'AltLeft' }[c] || (c >= 112 && c <= 123 ? 'F' + (c - 111) : '');
            } });
    }
    if (W.AbortController == null) {
        W.AbortController = function () { var s = this.signal = { aborted: false, _f: [], addEventListener: function (t, f) { s._f.push(f); }, removeEventListener: function () { } }; this.abort = function () { if (s.aborted)
            return; s.aborted = true; each(s._f, function (f) { f(); }); if (s.onabort)
            s.onabort(); }; };
    }
    if (!W.fetch) {
        var utf8 = function (u8) { var s = ''; for (var i = 0; i < u8.length; i += 8192)
            s += String.fromCharCode.apply(null, u8.subarray(i, i + 8192)); try {
            return decodeURIComponent(escape(s));
        }
        catch (e) {
            return s;
        } };
        W.fetch = function (url, o) {
            o = o || {};
            return new Promise(function (res, rej) {
                var x = new XMLHttpRequest();
                x.open(o.method || 'GET', String(url), true);
                x.responseType = 'arraybuffer';
                var h = o.headers || {};
                if (h.forEach && !(h instanceof Array))
                    h.forEach(function (v, k) { x.setRequestHeader(k, v); });
                else
                    for (var k in h)
                        x.setRequestHeader(k, h[k]);
                if (o.signal) {
                    if (o.signal.aborted)
                        return rej(new Error('AbortError'));
                    o.signal.addEventListener('abort', function () { x.abort(); var e = new Error('The user aborted a request.'); e.name = 'AbortError'; rej(e); });
                }
                x.onload = function () {
                    var buf = x.response || new ArrayBuffer(0), hd = x.getAllResponseHeaders();
                    res({ ok: x.status >= 200 && x.status < 300, status: x.status, statusText: x.statusText, url: String(url),
                        headers: { get: function (n) { return x.getResponseHeader(n); }, has: function (n) { return x.getResponseHeader(n) != null; }, raw: hd },
                        arrayBuffer: function () { return Promise.resolve(buf); }, text: function () { return Promise.resolve(utf8(new Uint8Array(buf))); },
                        json: function () { return Promise.resolve(JSON.parse(utf8(new Uint8Array(buf)))); }, blob: function () { return Promise.resolve(new Blob([buf], { type: x.getResponseHeader('Content-Type') || '' })); } });
                };
                x.onerror = function () { rej(new TypeError('Failed to fetch')); };
                x.ontimeout = x.onerror;
                var b = o.body;
                x.send(b == null ? null : b instanceof ArrayBuffer || typeof b == 'string' || (W.Blob && b instanceof Blob) || (W.FormData && b instanceof FormData) ? b : b.buffer ? b : String(b));
            });
        };
    }
    if (oldOne) {
        var RealAC = W.AudioContext || W.webkitAudioContext, ctxs = [];
        if (!RealAC)
            tell('no Web Audio in this browser');
        else {
            var fixNode = function (n) {
                var P = n && O.getPrototypeOf(n);
                if (!P || P.__fixed)
                    return;
                P.__fixed = 1;
                each([['start', 'noteOn'], ['stop', 'noteOff']], function (k) {
                    var f = P[k[0]] || P[k[1]];
                    if (!f)
                        return;
                    P[k[0]] = function (when) { return arguments.length ? f.apply(this, arguments) : f.call(this, 0); };
                });
            };
            var Wrap = function (o) { var c = new RealAC(); ctxs.push(c); try {
                fixNode(c.createOscillator());
                fixNode(c.createBufferSource());
            }
            catch (e) {
                tell('sound nodes: ' + e.message);
            } unlock(); setTimeout(function () { tell('sound: clock at ' + (+c.currentTime).toFixed(2) + ' s, ' + c.sampleRate + ' Hz' + (c.state ? ', ' + c.state : '')); }, 3000); return c; };
            Wrap.prototype = RealAC.prototype;
            var unlock = function () { each(ctxs, function (c) { if (c.currentTime > 0 && c.__un)
                return; try {
                var b = c.createBuffer(1, 1, c.sampleRate), s = c.createBufferSource();
                s.buffer = b;
                s.connect(c.destination);
                (s.start || s.noteOn).call(s, 0);
                c.__un = 1;
                if (c.resume)
                    c.resume();
            }
            catch (e) {
                tell('sound unlock: ' + e.message);
            } }); };
            D.addEventListener('touchend', unlock, true);
            D.addEventListener('click', unlock, true);
            D.addEventListener('touchstart', unlock, true);
            if (W.webkitAudioContext)
                W.webkitAudioContext = Wrap;
            if (W.AudioContext)
                W.AudioContext = Wrap;
        }
    }
    if (!W.AudioContext && W.webkitAudioContext) {
        W.AudioContext = W.webkitAudioContext;
        var AC = W.AudioContext.prototype, dec = AC.decodeAudioData;
        AC.decodeAudioData = function (b, ok, no) { var self = this; return new Promise(function (res, rej) { dec.call(self, b, function (x) { if (ok)
            ok(x); res(x); }, function (e) { if (no)
            no(e); rej(e || new Error('decode failed')); }); }); };
        def(AC, 'createGain', AC.createGainNode);
        def(AC, 'createDelay', AC.createDelayNode);
        def(AC, 'resume', function () { return Promise.resolve(); });
        def(AC, 'suspend', function () { return Promise.resolve(); });
        def(AC, 'close', function () { return Promise.resolve(); });
        if (!('state' in AC))
            O.defineProperty(AC, 'state', { get: function () { return 'running'; }, configurable: true });
        if (W.AudioBuffer) {
            def(AudioBuffer.prototype, 'copyToChannel', function (s, c, o) { this.getChannelData(c).set(s, o || 0); });
            def(AudioBuffer.prototype, 'copyFromChannel', function (d, c, o) { d.set(this.getChannelData(c).subarray(o || 0, (o || 0) + d.length)); });
        }
    }
    if (!W.PointerEvent) {
        var TYPES = ['pointerdown', 'pointermove', 'pointerup', 'pointercancel', 'pointerover', 'pointerout', 'pointerenter', 'pointerleave', 'gotpointercapture', 'lostpointercapture'];
        each([W.HTMLElement && HTMLElement.prototype, W.SVGElement && SVGElement.prototype, W.Document && Document.prototype, W], function (P) {
            if (!P)
                return;
            each(TYPES, function (t) {
                if (('on' + t) in P)
                    return;
                O.defineProperty(P, 'on' + t, { configurable: true, get: function () { var m = this.__on && this.__on[t]; return m ? m.f : null; }, set: function (f) {
                        var m = this.__on || (this.__on = {});
                        if (m[t])
                            this.removeEventListener(t, m[t].w);
                        m[t] = null;
                        if (typeof f == 'function') {
                            var self = this, w = function (e) { var r = f.call(self, e); if (r === false)
                                e.preventDefault(); return r; };
                            m[t] = { f: f, w: w };
                            this.addEventListener(t, w);
                        }
                    } });
            });
        });
        var FR = null, raf0 = W.requestAnimationFrame ? W.requestAnimationFrame.bind(W) : null;
        if (oldOne && raf0) {
            var timed = function (f) { return typeof f != 'function' ? f : function () { var a = Date.now(); try {
                return f.apply(this, arguments);
            }
            finally {
                if (FR) {
                    var d = Date.now() - a;
                    FR.js += d;
                    if (d > FR.top)
                        FR.top = d;
                }
            } }; };
            W.requestAnimationFrame = function (f) { return raf0(timed(f)); };
            var st0 = W.setTimeout, si0 = W.setInterval;
            W.setTimeout = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return st0.apply(W, a); };
            W.setInterval = function (f, ms) { var a = [].slice.call(arguments); a[0] = timed(f); return si0.apply(W, a); };
        }
        var TR = null, nTR = 0, slider = function (el) { for (var n = el; n && n.nodeType == 1; n = n.parentNode)
            if (n.getAttribute('role') == 'slider')
                return n; return null; };
        var trace = function (el) {
            var s = slider(el);
            if (!s || nTR >= 3 || TR)
                return;
            nTR++;
            if (raf0) {
                FR = { js: 0, top: 0, last: 0, gaps: [] };
                var loop = function () { if (!FR)
                    return; var n = Date.now(); if (FR.last)
                    FR.gaps.push(n - FR.last); FR.last = n; raf0(loop); };
                raf0(loop);
            }
            var at = Date.now(), last = 0, gaps = [], hand = [], seq = [], vals = [], kinds = {}, ids = {}, downs = 0, raw = 0, y0 = null, y1 = null;
            TR = { ev: function (type, id, kind, src, ms, target) {
                    var now = Date.now() - at;
                    kinds[kind] = 1;
                    ids[id] = 1;
                    if (type == 'pointerdown')
                        downs++;
                    if (type == 'pointermove') {
                        if (last)
                            gaps.push(now - last);
                        last = now;
                        hand.push(ms);
                        if (y0 == null)
                            y0 = src.clientY;
                        y1 = src.clientY;
                        vals.push(s.getAttribute('aria-valuenow'));
                    }
                    if (seq.length < 8 && !/over|out|enter|leave|capture/.test(type))
                        seq.push(type.slice(7, 9) + id + '@' + now + (ms > 8 ? '!' + ms : ''));
                    if (type == 'pointerup' || type == 'pointercancel')
                        done(type);
                }, raw: function () { raw++; } };
            var mx = function (a) { return a.length ? Math.max.apply(null, a) : 0; }, av = function (a) { var x = 0; a.forEach(function (v) { x += v; }); return a.length ? Math.round(x / a.length) : 0; };
            var done = function (how) {
                if (!TR)
                    return;
                TR = null;
                clearTimeout(tm);
                var fr = FR;
                FR = null;
                var took = Date.now() - at;
                tell('drag ' + nTR + ' on ' + (s.getAttribute('aria-label') || s.id || s.className) + ' ' + (Date.now() - at) + ' ms, ended by ' + how + '; finger moves ' + raw + ', pointer moves ' + (gaps.length + 1) +
                    ', gap avg/max ' + av(gaps) + '/' + mx(gaps) + ' ms, page took avg/max ' + av(hand) + '/' + mx(hand) + ' ms, downs ' + downs + ', ids ' + O.keys(ids) + ', kinds ' + O.keys(kinds) +
                    (fr ? ', frames ' + fr.gaps.length + ' gap avg/max ' + av(fr.gaps) + '/' + mx(fr.gaps) + ' ms, page scripts ' + Math.round(100 * fr.js / Math.max(1, took)) + '% of the time, longest ' + fr.top + ' ms' : '') +
                    ', y ' + Math.round(y0) + '>' + Math.round(y1) + ', values ' + vals.filter(function (v, i) { return i % Math.max(1, Math.ceil(vals.length / 12)) == 0; }).join(' ') + ' | ' + seq.join(' '));
            };
            var tm = setTimeout(function () { done('3 s'); }, 3000);
        };
        if (oldOne) {
            D.addEventListener('touchmove', function () { if (TR)
                TR.raw(); }, true);
            D.addEventListener('mousemove', function () { if (TR)
                TR.raw(); }, true);
        }
        var cap = {}, downAt = {}, lastTouch = 0, PRIMARY = null;
        var fire = function (type, target, src, id, kind, button, buttons) {
            if (!target)
                return true;
            var e = D.createEvent('Event');
            e.initEvent(type, !/enter|leave/.test(type), !/enter|leave|cancel|capture/.test(type));
            var r = target.getBoundingClientRect ? target.getBoundingClientRect() : { left: 0, top: 0 };
            var p = { pointerId: id, pointerType: kind, isPrimary: id === PRIMARY || kind == 'mouse', button: button, buttons: buttons, width: 1, height: 1, pressure: buttons ? 0.5 : 0, tiltX: 0, tiltY: 0,
                clientX: src.clientX, clientY: src.clientY, pageX: src.pageX, pageY: src.pageY, screenX: src.screenX, screenY: src.screenY, offsetX: src.clientX - r.left, offsetY: src.clientY - r.top, x: src.clientX, y: src.clientY,
                shiftKey: !!src.shiftKey, ctrlKey: !!src.ctrlKey, altKey: !!src.altKey, metaKey: !!src.metaKey, getCoalescedEvents: function () { return [e]; }, getPredictedEvents: function () { return []; } };
            for (var k in p)
                try {
                    O.defineProperty(e, k, { value: p[k], configurable: true });
                }
                catch (x) {
                    e[k] = p[k];
                }
            if (!TR)
                return target.dispatchEvent(e);
            var t0 = Date.now(), ok = target.dispatchEvent(e);
            TR.ev(type, id, kind, src, Date.now() - t0, target);
            return ok;
        };
        var setCap = function (id, el) { var old = cap[id]; cap[id] = el; if (old !== el) {
            if (old)
                fire('lostpointercapture', old, downAt[id] || {}, id, 'touch', -1, 0);
            if (el)
                fire('gotpointercapture', el, downAt[id] || {}, id, 'touch', -1, 0);
        } };
        def(EP, 'setPointerCapture', function (id) { if (id in cap || id == 1)
            setCap(id, this); });
        def(EP, 'releasePointerCapture', function (id) { if (cap[id] === this)
            setCap(id, null); });
        def(EP, 'hasPointerCapture', function (id) { return cap[id] === this; });
        var grabs = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.__pl || (n.__on && TYPES.some(function (t) { return n.__on[t]; })))
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var noTouch = function (el) {
            for (var n = el; n && n.nodeType == 1; n = n.parentNode) {
                if (n === D.documentElement || n === D.body)
                    break;
                if (n.getAttribute('role') == 'slider')
                    return true;
                for (var i = 0; i < (W.__TA || []).length; i++)
                    if (n.matches(W.__TA[i]))
                        return true;
            }
            return false;
        };
        var tid = function (t) { return 2 + t.identifier; }, moved = {};
        D.addEventListener('touchstart', function (ev) {
            lastTouch = Date.now();
            each(ev.changedTouches, function (t) {
                var id = tid(t), el = t.target.nodeType == 1 ? t.target : t.target.parentNode;
                if (PRIMARY == null)
                    PRIMARY = id;
                downAt[id] = { t: el, x: t.clientX, y: t.clientY, at: Date.now(), grab: grabs(el) };
                cap[id] = el;
                moved[id] = 0;
                fire('pointerover', el, t, id, 'touch', 0, 1);
                fire('pointerenter', el, t, id, 'touch', 0, 1);
                trace(el);
                fire('pointerdown', el, t, id, 'touch', 0, 1);
                if (noTouch(el) && ev.cancelable)
                    ev.preventDefault();
            });
        }, { passive: false, capture: true });
        D.addEventListener('touchmove', function (ev) {
            lastTouch = Date.now();
            var stop = false;
            each(ev.changedTouches, function (t) { var id = tid(t), d = downAt[id]; if (!d)
                return; if (Math.abs(t.clientX - d.x) + Math.abs(t.clientY - d.y) > 10)
                moved[id] = 1; if (d.grab)
                stop = true; fire('pointermove', cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t, t, id, 'touch', -1, 1); });
            if (stop && ev.cancelable)
                ev.preventDefault();
        }, { passive: false, capture: true });
        var end = function (ev) {
            lastTouch = Date.now();
            var cancel = ev.type == 'touchcancel';
            each(ev.changedTouches, function (t) {
                var id = tid(t), d = downAt[id];
                if (!d)
                    return;
                var el = cap[id] || D.elementFromPoint(t.clientX, t.clientY) || d.t;
                fire(cancel ? 'pointercancel' : 'pointerup', el, t, id, 'touch', 0, 0);
                if (cap[id] && cap[id] !== d.t)
                    fire('lostpointercapture', cap[id], t, id, 'touch', -1, 0);
                fire('pointerout', el, t, id, 'touch', -1, 0);
                fire('pointerleave', el, t, id, 'touch', -1, 0);
                if (!cancel && !moved[id] && Date.now() - d.at < 700 && ev.cancelable && !/^(INPUT|SELECT|TEXTAREA|LABEL|OPTION)$/.test(d.t.tagName) && !d.t.isContentEditable && W.__fastClick !== false) {
                    ev.preventDefault();
                    var c = D.createEvent('MouseEvents');
                    c.initMouseEvent('click', true, true, W, 1, t.screenX, t.screenY, t.clientX, t.clientY, false, false, false, false, 0, null);
                    d.t.dispatchEvent(c);
                }
                delete cap[id];
                delete downAt[id];
                delete moved[id];
                if (PRIMARY === id)
                    PRIMARY = null;
            });
        };
        D.addEventListener('touchend', end, true);
        D.addEventListener('touchcancel', end, true);
        var mb = 0, ghost = function () { return Date.now() - lastTouch < 1000; };
        var bit = function (b) { return b == 0 ? 1 : b == 1 ? 4 : b == 2 ? 2 : 0; };
        D.addEventListener('mousedown', function (e) { if (ghost())
            return; trace(e.target); mb |= bit(e.button); downAt[1] = { t: e.target }; if (!cap[1])
            cap[1] = null; fire('pointerdown', e.target, e, 1, 'mouse', e.button, mb); }, true);
        D.addEventListener('mousemove', function (e) { if (ghost())
            return; fire('pointermove', cap[1] || e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseup', function (e) { if (ghost())
            return; mb &= ~bit(e.button); var el = cap[1] || e.target; fire('pointerup', el, e, 1, 'mouse', e.button, mb); if (!mb && cap[1]) {
            var c = cap[1];
            cap[1] = null;
            fire('lostpointercapture', c, e, 1, 'mouse', -1, 0);
        } }, true);
        D.addEventListener('mouseover', function (e) { if (ghost())
            return; fire('pointerover', e.target, e, 1, 'mouse', -1, mb); }, true);
        D.addEventListener('mouseout', function (e) { if (ghost())
            return; fire('pointerout', e.target, e, 1, 'mouse', -1, mb); }, true);
        W.PointerEvent = function PointerEvent() { };
        W.__pointerShim = true;
    }
})();
</script>
<meta name=viewport content="width=device-width,initial-scale=1,user-scalable=no,viewport-fit=cover"><meta name=theme-color content="#111111">
<meta name=mobile-web-app-capable content=yes><meta name=apple-mobile-web-app-capable content=yes><title>Rosetta Analog</title>
<style>*{box-sizing:border-box;-webkit-user-select:none;-webkit-user-select:none;user-select:none;-webkit-tap-highlight-color:transparent}
body{--print:#121315;margin:0;height:100vh;overflow:hidden;background:#111;color:var(--print);font:700 10px/1 "Helvetica Neue Condensed","Arial Narrow","Roboto Condensed",Arial,sans-serif;letter-spacing:.4px;touch-action:none;overscroll-behavior:none}
#rig{position:fixed;left:0;top:0;width:1320px;height:700px;-webkit-transform-origin:0 0;transform-origin:0 0;display:grid;grid-template-rows:36px minmax(0,1fr) minmax(0,1fr) 58px;gap:10px;padding:0 14px 10px;background:url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='600' height='200'%3E%3Cfilter id='n' x='0' y='0' width='1' height='1'%3E%3CfeTurbulence type='fractalNoise' baseFrequency='.006 .75' numOctaves='3' stitchTiles='stitch'/%3E%3CfeColorMatrix values='0 0 0 0 .1 0 0 0 0 .11 0 0 0 0 .13 0 0 0 1.1 -.4'/%3E%3C/filter%3E%3Crect width='600' height='200' filter='url(%23n)'/%3E%3C/svg%3E"),
 linear-gradient(103deg,#dfe2e5,#f6f7f8 14%,#ccd0d4 30%,#eceef0 46%,#bcc1c6 63%,#e8eaec 80%,#c6cacf)}
#strip{display:flex;align-items:center;gap:8px;white-space:nowrap;margin:0 -14px;padding:0 16px;background:#141516;color:#e4e6e8;box-shadow:0 1px 0 #fff}
#strip b{font-size:15px;letter-spacing:1.8px;background:linear-gradient(90deg,#ff2d46,#ffb300,#3ddc84,#2bb3ff,#b05cff);-webkit-background-clip:text;-webkit-background-clip:text;background-clip:text;color:rgba(0,0,0,0)}
#strip>i{font:italic 700 15px Georgia,"Times New Roman",serif;margin-right:6px}
#strip a,#strip button,#strip select{color:#e4e6e8;background:#222427;font:inherit;text-decoration:none;font-size:10px;letter-spacing:1px;border:1px solid #74777a;padding:0 10px;height:26px;display:flex;align-items:center;border-radius:2px}
#strip select{max-width:170px}
#strip button:disabled,#strip select:disabled{opacity:.45}
#strip button:active{background:#4a4d52}
#say{flex:1;overflow:hidden;text-overflow:ellipsis;font-weight:400;color:#9fa3a8;letter-spacing:.3px;text-align:right}
#say.bad{color:#ff8a6a}
.row{display:grid;gap:10px;min-height:0}
#r1{grid-template-columns:.8fr 1.5fr 1.25fr 1.05fr}
#r2{grid-template-columns:1fr 1fr 1.55fr 1.1fr 1.15fr}
.m{position:relative;border:1.5px solid var(--print);border-radius:4px;display:flex;flex-direction:column;padding:0 8px 6px;min-width:0}
.m h3{margin:0 -8px 4px;padding:5px 8px 4px;font-size:12px;letter-spacing:2px;border-bottom:1.5px solid var(--print);display:flex;justify-content:space-between}
.m h3 small{font-size:9px;letter-spacing:1px;font-weight:400}
.kn,.jk{display:flex;justify-content:space-around;align-items:flex-start;gap:4px}
.kn{flex:1;align-items:center}
.k{display:flex;flex-direction:column;align-items:center;gap:2px;cursor:ns-resize;touch-action:none;min-width:0}
.k span{white-space:nowrap;min-height:10px}
.k div{position:relative;width:58px;height:58px;display:grid;place-items:center}
.k svg{position:absolute;top:0;right:0;bottom:0;left:0;width:100%;height:100%;stroke:var(--print);stroke-width:1.1}
.k i{width:38px;height:38px;border-radius:50%;background:repeating-conic-gradient(#0d0e0f 0 8deg,#34363a 8deg 15deg);box-shadow:0 3px 4px rgba(0,0,0,0.533)}
.k b,.k u{position:absolute;left:50%;top:50%}
.k b{width:27px;height:27px;margin:-13.5px;border-radius:50%;box-shadow:0 0 0 1px #000;background:conic-gradient(#fff,#a9aeb3 10%,#eef0f1 22%,#8f959a 36%,#f4f5f6 50%,#a3a8ad 60%,#eceeef 72%,#8d9398 86%,#fff)}
.k u{width:3px;height:13px;margin:-13.5px -1.5px 0;-webkit-transform-origin:50% 13.5px;transform-origin:50% 13.5px;background:#0b0c0d;border-radius:1px}
.k.s div{width:36px;height:36px}
.k.s i{width:24px;height:24px}
.k.s b{width:17px;height:17px;margin:-8.5px}
.k.s u{width:2px;height:8px;margin:-8.5px -1px 0;-webkit-transform-origin:50% 8.5px;transform-origin:50% 8.5px}
.k.s span{font-size:9px}
.k.d span{color:#b3122a}
.j{display:flex;flex-direction:column;align-items:center;gap:3px;min-width:44px;padding:3px 2px 0;border-radius:4px}
.j.o{background:#17181a;color:#e4e6e8;padding-bottom:4px}
.h{width:30px;height:30px;border-radius:50%;cursor:pointer;touch-action:none;background:radial-gradient(#050505 0 34%,#3a3c3f 36%,#d9dcdf 44%,#8b9095 60%,#f2f3f4 72%,#7d8287 100%);box-shadow:0 1px 2px rgba(0,0,0,0.6)}
.h.sel{box-shadow:0 0 0 3px #ffb300,0 0 12px 3px #ffb300}
.h.no{-webkit-animation:no .3s;animation:no .3s}
@-webkit-keyframes no{25%{-webkit-transform:translateX(-4px);transform:translateX(-4px)}
75%{-webkit-transform:translateX(4px);transform:translateX(4px)}}
@keyframes no{25%{-webkit-transform:translateX(-4px);transform:translateX(-4px)}
75%{-webkit-transform:translateX(4px);transform:translateX(4px)}}
#ctl .jk{flex-wrap:wrap;justify-content:center;gap:6px 4px}
#ctl .j{min-width:46px}
#cab{position:absolute;left:0;top:0;width:1320px;height:700px;pointer-events:none;overflow:visible}
#cab path{fill:none;stroke-linecap:round}
#cab .z{opacity:.45;stroke-dasharray:2 9}
#keys{display:flex;gap:4px;align-items:stretch}
#keys button{flex:1;border:0;border-radius:2px;font:inherit;font-size:11px;letter-spacing:1px;color:var(--print);background:linear-gradient(#f4f5f6,#d3d6d9 30%,#aeb3b8);box-shadow:inset 0 1px 0 #fff,0 0 0 1px #2a2c2f,0 2px 3px rgba(0,0,0,0.467);touch-action:none}
#keys button.d{background:#a3a8ad;box-shadow:inset 0 2px 3px rgba(0,0,0,0.4),0 0 0 1px #333}
#keys span{display:flex;align-items:center;padding:0 10px;font-size:11px;letter-spacing:1.5px}
@supports not (--a:0){body{color:#121315}
.m{border:1.5px solid #121315}
.m h3{border-bottom:1.5px solid #121315}
.k svg{stroke:#121315}
#keys button{color:#121315}}
@supports not (display:grid){#strip>*+*{margin-left:8px}
.kn>*+*,.jk>*+*{margin-left:4px}
.k>*+*{margin-top:2px}
.j>*+*{margin-top:3px}
#keys>*+*{margin-left:4px}
#rig{display:block;display:block;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#rig>*+*{margin-top:10px}
.row{display:block;display:block;-webkit-flex-wrap:wrap;flex-wrap:wrap}
.row>*+*{margin-top:10px}
#r1{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#r1>*:nth-child(4n+1){width:calc((100% - 0px) * 0.17391);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#r1>*:nth-child(4n+2){width:calc((100% - 0px) * 0.32609);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#r1>*:nth-child(4n+3){width:calc((100% - 0px) * 0.27174);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#r1>*:nth-child(4n+4){width:calc((100% - 0px) * 0.22826);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#r2{display:-webkit-flex;display:flex;-webkit-flex-wrap:wrap;flex-wrap:wrap}
#r2>*:nth-child(5n+1){width:calc((100% - 0px) * 0.17241);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#r2>*:nth-child(5n+2){width:calc((100% - 0px) * 0.17241);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#r2>*:nth-child(5n+3){width:calc((100% - 0px) * 0.26724);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#r2>*:nth-child(5n+4){width:calc((100% - 0px) * 0.18966);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
#r2>*:nth-child(5n+5){width:calc((100% - 0px) * 0.19828);-webkit-flex:none;flex:none;margin-right:0;margin-top:0;margin-left:0}
.k div{display:block;display:block;-webkit-flex-wrap:wrap;flex-wrap:wrap}}</style>
<div id=rig>
<div id=strip><b>ROSETTA</b><i>Analog</i><select id=p aria-label=Program disabled></select><select id=g aria-label=Keygroup disabled></select><button id=u disabled>UNDO ALL</button><span id=say>connecting</span><a href=/mods>MATRIX</a><a href=/knobs>KNOBS</a><a href=/>PADS</a></div>
<div class=row id=r1></div><div class=row id=r2></div>
<div id=keys><span>PLAY</span></div>
<svg id=cab></svg>
</div>
<script>var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
var AK = '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.', two = function (v) { return [v & 127, v >> 7]; }, nibs = function (b) { return b.flatMap(function (v) { return [v & 15, v >> 4]; }); };
var toHex = function (b) { return b.map(function (x) { return x.toString(16).padStart(2, 0); }).join(''); }, fromHex = function (s) { return (s.match(/../g) || []).map(function (x) { return parseInt(x, 16); }); };
var msg = function (ch, op) {
    var a = [];
    for (var _i = 2; _i < arguments.length; _i++) {
        a[_i - 2] = arguments[_i];
    }
    return __spreadArray(__spreadArray([0xF0, 0x47, ch, op, 0x48], __read(a), false), [0xF7], false);
};
var split = function (b) {
    var e_1, _a;
    var r = [];
    var m = null;
    try {
        for (var b_1 = __values(b), b_1_1 = b_1.next(); !b_1_1.done; b_1_1 = b_1.next()) {
            var x = b_1_1.value;
            if (x == 0xF0)
                m = [];
            if (m)
                m.push(x);
            if (x == 0xF7 && m) {
                r.push(m);
                m = null;
            }
        }
    }
    catch (e_1_1) { e_1 = { error: e_1_1 }; }
    finally {
        try {
            if (b_1_1 && !b_1_1.done && (_a = b_1.return)) _a.call(b_1);
        }
        finally { if (e_1) throw e_1.error; }
    }
    return r;
};
var part = function (ch, op, item, kg, at, n) { return msg.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([ch, op], __read(two(item)), false), [kg], false), __read(two(at)), false), __read(two(n)), false)); };
var put = function (ch, op, item, kg, at, b) { return msg.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray(__spreadArray([ch, op], __read(two(item)), false), [kg], false), __read(two(at)), false), __read(two(b.length)), false), __read(nibs(b)), false)); };
var piece = function (m, n) { var d = m.slice(12, -1); if (d.length != 2 * n)
    throw Error('The answer was cut short'); return Array.from({ length: n }, function (_, i) { return d[2 * i] | d[2 * i + 1] << 4; }); };
var names = function (m) { return Array.from({ length: m[5] | m[6] << 7 }, function (_, k) { return m.slice(7 + 12 * k, 19 + 12 * k).map(function (c) { return AK[c] || ' '; }).join('').trim(); }); };
var P = { tune: ['h', 0x42, -50, 50], cut: ['k', 7, 0, 99], res: ['k', 0x95, 0, 15], trk: ['k', 8, -24, 24], lvl: ['h', 0x19, 0, 99], vel: ['h', 0x1A, -50, 50], pan: ['h', 0x18, -50, 50],
    a1: ['k', 12, 0, 99], d1: ['k', 13, 0, 99], s1: ['k', 14, 0, 99], r1: ['k', 15, 0, 99], a2: ['k', 20, 0, 99], d2: ['k', 21, 0, 99], s2: ['k', 22, 0, 99], r2: ['k', 23, 0, 99],
    w1: ['h', 0x61, 0, 3], l1r: ['h', 0x21, 0, 99], l1d: ['h', 0x22, 0, 99], l1y: ['h', 0x23, 0, 99], l1m: ['h', 0x24, 0, 99], w2: ['h', 0x62, 0, 3], l2r: ['h', 0x1D, 0, 99], l2d: ['h', 0x1E, 0, 99], l2y: ['h', 0x1F, 0, 99] };
var IN = [['VIB', null, 'k', 0x96], ['PITCH', 0x57, 'k', 0x9A], ['CV 1', 0x54, 'k', 0x97], ['CV 2', 0x55, 'k', 0x98], ['CV 3', 0x56, 'k', 0x99],
    ['AM 1', 0x4F, 'h', 0x5C], ['AM 2', 0x50, 'h', 0x5D], ['AM 3', 0x58, 'k', 0x9B], ['PAN 1', 0x4C, 'h', 0x59], ['PAN 2', 0x4D, 'h', 0x5A], ['PAN 3', 0x4E, 'h', 0x5B],
    ['RATE', 0x51, 'h', 0x5E], ['DEPTH', 0x52, 'h', 0x5F], ['DELAY', 0x53, 'h', 0x60]];
var OUT = { 7: 'LFO 1', 8: 'LFO 2', 9: 'ENV 1', 10: 'ENV 2', 5: 'VELO', 6: 'KEY', 1: 'WHEEL', 2: 'BEND', 3: 'AFTER', 4: 'EXT', 11: '-WHEEL', 12: '-BEND', 13: '-EXT', 14: 'ENV 3' };
var COL = { 7: '#e8323c', 8: '#f2a41c', 9: '#2f7de1', 10: '#27a65a', 5: '#9b4fd6', 6: '#d9468f', 1: '#1fb3c4', 2: '#e0682a', 3: '#6b7d21', 4: '#8a5a3c', 11: '#3c4bb8', 12: '#c43a2f', 13: '#555a60', 14: '#2aa198' };
var WAVES = ['TRI', 'SAW', 'SQR', 'RND'];
var HP = [0x18, 75], KP = [[7, 17], [0x95, 11]];
var sgn = function (v) { return v > 127 ? v - 256 : v; }, byte = function (v) { return v & 255; }, lim = function (v, a, b) { return Math.max(a, Math.min(b, v)); };
var $ = function (i) { return document.getElementById(i); }, say = function (t, bad) { $('say').textContent = t; $('say').className = bad ? 'bad' : ''; };
var ch = 0, was = null, now = null, item = 0, busy = 0, want = {}, gen = 0;
var copy = function (o) { return JSON.parse(JSON.stringify(o)); };
var keep = function (k, v) { try {
    return v === undefined ? localStorage[k] : localStorage[k] = v;
}
catch (e) { } };
var line = Promise.resolve();
var ask = function (ms) { return line = line.catch(function () { return 0; }).then(function () { return __awaiter(void 0, void 0, void 0, function () {
    var r, _loop_1, i, r_1, r_1_1, m;
    var e_2, _a;
    return __generator(this, function (_b) {
        switch (_b.label) {
            case 0:
                r = [];
                _loop_1 = function (i) {
                    var p, c, t, a, x, e_3, s;
                    return __generator(this, function (_c) {
                        switch (_c.label) {
                            case 0:
                                p = ms.slice(i, i + 24);
                                c = new AbortController(), t = setTimeout(function () { return c.abort(); }, 15000);
                                a = void 0, x = void 0;
                                _c.label = 1;
                            case 1:
                                _c.trys.push([1, 4, 5, 6]);
                                return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: toHex(p.flat()), signal: c.signal })];
                            case 2:
                                a = _c.sent();
                                return [4, a.text()];
                            case 3:
                                x = _c.sent();
                                return [3, 6];
                            case 4:
                                e_3 = _c.sent();
                                throw Error('The panel is gone');
                            case 5:
                                clearTimeout(t);
                                return [7];
                            case 6:
                                if (!a.ok)
                                    throw Error(x);
                                s = split(fromHex(x));
                                if (s.length != p.length)
                                    throw Error('An answer is missing');
                                r.push.apply(r, __spreadArray([], __read(s), false));
                                return [2];
                        }
                    });
                };
                i = 0;
                _b.label = 1;
            case 1:
                if (!(i < ms.length)) return [3, 4];
                return [5, _loop_1(i)];
            case 2:
                _b.sent();
                _b.label = 3;
            case 3:
                i += 24;
                return [3, 1];
            case 4:
                try {
                    for (r_1 = __values(r), r_1_1 = r_1.next(); !r_1_1.done; r_1_1 = r_1.next()) {
                        m = r_1_1.value;
                        if (m[3] == 0x16 && m[5])
                            throw Error('The S2000 said no. Was the program deleted? Reload the page.');
                    }
                }
                catch (e_2_1) { e_2 = { error: e_2_1 }; }
                finally {
                    try {
                        if (r_1_1 && !r_1_1.done && (_a = r_1.return)) _a.call(r_1);
                    }
                    finally { if (e_2) throw e_2.error; }
                }
                return [2, r];
        }
    });
}); }); };
function readProg(i) {
    return __awaiter(this, void 0, void 0, function () {
        var s, _a, n, q, k, KP_1, KP_1_1, _b, o, c, b, _loop_2, k;
        var e_4, _c;
        return __generator(this, function (_d) {
            switch (_d.label) {
                case 0:
                    s = { h: {}, k: [] };
                    _a = piece;
                    return [4, ask([part(ch, 0x27, i, 0, HP[0], HP[1])])];
                case 1:
                    _a.apply(void 0, [(_d.sent())[0], HP[1]]).forEach(function (v, x) { return s.h[HP[0] + x] = v; });
                    n = s.h[0x2A], q = [];
                    for (k = 0; k < n; k++)
                        try {
                            for (KP_1 = (e_4 = void 0, __values(KP)), KP_1_1 = KP_1.next(); !KP_1_1.done; KP_1_1 = KP_1.next()) {
                                _b = __read(KP_1_1.value, 2), o = _b[0], c = _b[1];
                                q.push(part(ch, 0x29, i, k, o, c));
                            }
                        }
                        catch (e_4_1) { e_4 = { error: e_4_1 }; }
                        finally {
                            try {
                                if (KP_1_1 && !KP_1_1.done && (_c = KP_1.return)) _c.call(KP_1);
                            }
                            finally { if (e_4) throw e_4.error; }
                        }
                    return [4, ask(q)];
                case 2:
                    b = _d.sent();
                    _loop_2 = function (k) {
                        s.k[k] = {};
                        KP.forEach(function (_a, j) {
                            var _b = __read(_a, 2), o = _b[0], c = _b[1];
                            return piece(b[k * KP.length + j], c).forEach(function (v, x) { return s.k[k][o + x] = v; });
                        });
                    };
                    for (k = 0; k < n; k++) {
                        _loop_2(k);
                    }
                    return [2, s];
            }
        });
    });
}
var kgs = function () { var g = +$('g').value; return now.k.map(function (_, i) { return i; }).filter(function (i) { return g < 0 || i == g; }); }, kv = function (s, at) { return s.k[kgs()[0]][at]; };
var pv = function (s, id) { var p = P[id], v = p[0] == 'h' ? s.h[p[1]] : kv(s, p[1]); return p[2] < 0 ? sgn(v) : v; };
var srcOf = function (s, i) { return IN[i][1] == null ? 7 : s.h[IN[i][1]]; }, amtOf = function (s, i) { return sgn(IN[i][2] == 'h' ? s.h[IN[i][3]] : kv(s, IN[i][3])); };
var plugged = function (s, i) { return IN[i][1] == null ? amtOf(s, i) != 0 : srcOf(s, i) != 0; };
function change(c) {
    var out = [], h = function (at, v) { if (now.h[at] !== v) {
        now.h[at] = v;
        out.push(put(ch, 0x28, item, 0, at, [v]));
    } }, k = function (at, v, lo, hi) {
        var e_5, _a;
        var f = function (x) { return lo < 0 ? sgn(x) : x; }, d = v - f(kv(now, at));
        if (d)
            try {
                for (var _b = __values(kgs()), _c = _b.next(); !_c.done; _c = _b.next()) {
                    var i = _c.value;
                    var x = byte(lim(f(now.k[i][at]) + d, lo, hi));
                    if (now.k[i][at] !== x) {
                        now.k[i][at] = x;
                        out.push(put(ch, 0x2A, item, i, at, [x]));
                    }
                }
            }
            catch (e_5_1) { e_5 = { error: e_5_1 }; }
            finally {
                try {
                    if (_c && !_c.done && (_a = _b.return)) _a.call(_b);
                }
                finally { if (e_5) throw e_5.error; }
            }
    }, every = function (at, v) { return now.k.forEach(function (o, i) { if (o[at] !== v) {
        o[at] = v;
        out.push(put(ch, 0x2A, item, i, at, [v]));
    } }); };
    if (c.t == 's') {
        h(IN[c.i][1], c.v);
        if (c.v == 10 && now.k.some(function (o) { return !o[0x9C] && !o[0x9E]; })) {
            every(0x9C, 99);
            every(0x9E, 99);
        }
    }
    else if (c.t == 'a') {
        var r = IN[c.i];
        r[2] == 'h' ? h(r[3], byte(lim(c.v, -50, 50))) : k(r[3], c.v, -50, 50);
    }
    else {
        var p = P[c.id];
        p[0] == 'h' ? h(p[1], byte(lim(c.v, p[2], p[3]))) : k(p[1], c.v, p[2], p[3]);
    }
    return out;
}
var undoMsgs = function () {
    var out = [];
    for (var at in was.h)
        if (was.h[at] !== now.h[at])
            out.push(put(ch, 0x28, item, 0, +at, [was.h[at]]));
    was.k.forEach(function (o, i) { for (var at in o)
        if (o[at] !== now.k[i][at])
            out.push(put(ch, 0x2A, item, i, +at, [o[at]])); });
    return out;
};
function pump() {
    return __awaiter(this, void 0, void 0, function () {
        var mine, w, c, before, m, e_6, e_7;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    if (busy)
                        return [2];
                    busy = 1;
                    mine = gen;
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 9, 10, 11]);
                    w = void 0;
                    _a.label = 2;
                case 2:
                    if (!(mine == gen && (w = Object.keys(want)[0]) !== undefined)) return [3, 8];
                    c = want[w], before = copy(now), m = change(c);
                    if (!m.length) return [3, 6];
                    _a.label = 3;
                case 3:
                    _a.trys.push([3, 5, , 6]);
                    return [4, ask(m)];
                case 4:
                    _a.sent();
                    return [3, 6];
                case 5:
                    e_6 = _a.sent();
                    now = before;
                    throw e_6;
                case 6:
                    if (want[w] === c)
                        delete want[w];
                    if (mine == gen)
                        show();
                    _a.label = 7;
                case 7: return [3, 2];
                case 8:
                    if (mine == gen && was)
                        say('You hear it on the next note. Nothing is saved to disk.');
                    return [3, 11];
                case 9:
                    e_7 = _a.sent();
                    if (mine == gen) {
                        want = {};
                        say(e_7.message, 1);
                        openProg(1);
                    }
                    return [3, 11];
                case 10:
                    busy = 0;
                    if (Object.keys(want).length)
                        pump();
                    return [7];
                case 11: return [2];
            }
        });
    });
}
var go = function (w, c) { if (!now)
    return; want[w] = c; pump(); };
var kn = function (id, name, s) { return "<div class=\"k".concat(s ? ' s' : '', "\" data-p=\"").concat(id, "\" tabindex=0 role=slider aria-label=\"").concat(name, "\"><span>").concat(name, "</span><div>").concat(SCALE, "<i></i><b></b><u></u></div></div>"); };
var SCALE = '<svg viewBox="0 0 62 62">' + Array.from({ length: 11 }, function (_, i) { var a = (i * 28 - 140) * Math.PI / 180, x = function (r) { return 31 + Math.sin(a) * r; }, y = function (r) { return 31 - Math.cos(a) * r; }; return "<path d=\"M".concat(x(23.5), " ").concat(y(23.5), "L").concat(x(i % 5 ? 26 : 27.5), " ").concat(y(i % 5 ? 26 : 27.5), "\"/>"); }).join('') + '</svg>';
var inj = function (i) { return "<div class=j><span class=h data-i=".concat(i, " role=button aria-label=\"").concat(IN[i][0], " input\"></span><span>").concat(IN[i][0], "</span>").concat(kn('m' + i, 'AMT', 1), "</div>"); };
var outj = function (s) { return "<div class=\"j o\"><span class=h data-o=".concat(s, " role=button aria-label=\"").concat(OUT[s], " output\"></span><span>").concat(OUT[s], "</span></div>"); };
var mod = function (t, sub, knobs, jacks, id) { return "<div class=m".concat(id ? ' id=' + id : '', "><h3>").concat(t, "<small>").concat(sub, "</small></h3><div class=kn>").concat(knobs, "</div><div class=jk>").concat(jacks, "</div></div>"); };
$('r1').innerHTML = mod('VCO', 'PITCH', kn('tune', 'TUNE'), inj(0) + inj(1)) + mod('VCF', 'FILTER', kn('cut', 'CUTOFF') + kn('res', 'RESO') + kn('trk', 'KEY TRK'), inj(2) + inj(3) + inj(4))
    + mod('VCA', 'VOLUME', kn('lvl', 'LEVEL') + kn('vel', 'VELO'), inj(5) + inj(6) + inj(7)) + mod('PAN', 'STEREO', kn('pan', 'PAN'), inj(8) + inj(9) + inj(10));
$('r2').innerHTML = mod('ENV 1', 'VOLUME', kn('a1', 'A') + kn('d1', 'D') + kn('s1', 'S') + kn('r1', 'R'), outj(9)) + mod('ENV 2', 'FILTER', kn('a2', 'A') + kn('d2', 'D') + kn('s2', 'S') + kn('r2', 'R'), outj(10))
    + mod('LFO 1', 'VIBRATO', kn('w1', 'WAVE') + kn('l1r', 'RATE') + kn('l1d', 'DEPTH') + kn('l1y', 'DELAY') + kn('l1m', 'WHEEL'), inj(11) + inj(12) + inj(13) + outj(7))
    + mod('LFO 2', '', kn('w2', 'WAVE') + kn('l2r', 'RATE') + kn('l2d', 'DEPTH') + kn('l2y', 'DELAY'), outj(8)) + mod('CONTROL', '', "<div class=jk>".concat([5, 6, 1, 2, 3, 4, 11, 12, 13, 14].map(outj).join(''), "</div>"), '', 'ctl');
var rig = $('rig'), W = 1320, H = 700;
var rot = false, sc = 1, ox = 0, oy = 0;
function size() {
    rot = innerHeight > innerWidth;
    var vw = rot ? innerHeight : innerWidth, vh = rot ? innerWidth : innerHeight;
    sc = Math.min(vw / W, vh / H);
    ox = (vw - W * sc) / 2;
    oy = (vh - H * sc) / 2;
    rig.style.transform = rot ? "translate(".concat(innerWidth - oy, "px,").concat(ox, "px) rotate(90deg) scale(").concat(sc, ")") : "translate(".concat(ox, "px,").concat(oy, "px) scale(").concat(sc, ")");
    cables();
}
var toRig = function (e) { return rot ? [(e.clientY - ox) / sc, (innerWidth - oy - e.clientX) / sc] : [(e.clientX - ox) / sc, (e.clientY - oy) / sc]; };
var ctr = function (el) { var x = el.offsetWidth / 2, y = el.offsetHeight / 2; for (var e = el; e && e != rig; e = e.offsetParent) {
    x += e.offsetLeft;
    y += e.offsetTop;
} return [x, y]; };
var kval = function (id) { return want[id] ? want[id].v : /^m\d+$/.test(id) ? amtOf(now, +id.slice(1)) : pv(now, id); };
var krange = function (id) { return /^m\d+$/.test(id) ? [-50, 50] : [P[id][2], P[id][3]]; };
var ktext = function (id, v) { return /^w\d$/.test(id) ? WAVES[v] : krange(id)[0] < 0 && v > 0 ? '+' + v : '' + v; };
function knobShow(d) {
    var id = d.dataset.p, _a = __read(krange(id), 2), lo = _a[0], hi = _a[1], v = now ? kval(id) : lo, f = (v - lo) / (hi - lo), nm = d.getAttribute('aria-label');
    d.querySelector('i').style.transform = d.querySelector('u').style.transform = "rotate(".concat(f * 280 - 140, "deg)");
    d.firstChild.textContent = d.classList.contains('d') || /^w\d$/.test(id) ? ktext(id, v) : nm;
    d.setAttribute('aria-valuenow', v);
    d.setAttribute('aria-valuetext', ktext(id, v));
}
document.querySelectorAll('.k').forEach(function (d) {
    var id = d.dataset.p, _a = __read(krange(id), 2), lo = _a[0], hi = _a[1];
    var y = null, acc = 0, tapped = 0;
    var set = function (v) { v = lim(Math.round(v), lo, hi); if (v === kval(id))
        return; /^m\d+$/.test(id) ? go(id, { t: 'a', i: +id.slice(1), v: v }) : go(id, { t: 'p', id: id, v: v }); knobShow(d); cables(); };
    d.onpointerdown = function (e) { if (!now)
        return; e.preventDefault(); d.setPointerCapture(e.pointerId); if (e.timeStamp - tapped < 300)
        set(lo < 0 ? 0 : kval(id)); tapped = e.timeStamp; y = toRig(e); acc = 0; d.classList.add('d'); knobShow(d); };
    d.onpointermove = function (e) { if (!y)
        return; var p = toRig(e); acc += ((y[1] - p[1]) + (p[0] - y[0]) * .5) * (hi - lo) / 170; y = p; var n = Math.trunc(acc); if (n) {
        acc -= n;
        set(kval(id) + n);
    } };
    d.onpointerup = d.onpointercancel = function () { y = null; d.classList.remove('d'); knobShow(d); };
    d.addEventListener('wheel', function (e) { e.preventDefault(); if (now)
        set(kval(id) + (e.deltaY < 0 ? 1 : -1)); }, { passive: false });
    d.onkeydown = function (e) { var u = { ArrowUp: 1, ArrowRight: 1, ArrowDown: -1, ArrowLeft: -1 }[e.key]; if (u && now) {
        e.preventDefault();
        set(kval(id) + u);
    } };
});
var jackOut = function (s) { return document.querySelector(".h[data-o=\"".concat(s, "\"]")); }, jackIn = function (i) { return document.querySelector(".h[data-i=\"".concat(i, "\"]")); };
var sag = function (_a, _b) {
    var _c = __read(_a, 2), x1 = _c[0], y1 = _c[1];
    var _d = __read(_b, 2), x2 = _d[0], y2 = _d[1];
    var y = Math.min(Math.max(y1, y2) + 24 + Math.abs(x2 - x1) * .3, H + 20);
    return "M".concat(x1, " ").concat(y1, "C").concat(x1 + (x2 - x1) / 3, " ").concat(y, ",").concat(x2 - (x2 - x1) / 3, " ").concat(y, ",").concat(x2, " ").concat(y2);
};
var wire = function (a, b, c, faint) {
    var z = faint ? ' class="z"' : '', d = sag(a, b), plug = function (_a) {
        var _b = __read(_a, 2), x = _b[0], y = _b[1];
        return "<circle cx=\"".concat(x, "\" cy=\"").concat(y, "\" r=\"9\" fill=\"#17181a\"></circle><circle cx=\"").concat(x, "\" cy=\"").concat(y, "\" r=\"6\" fill=\"").concat(c, "\"></circle>");
    };
    return "<path d=\"".concat(d, "\" stroke=\"rgba(0,0,0,0.467)\" stroke-width=\"10\"").concat(z, "></path><path d=\"").concat(d, "\" stroke=\"").concat(c, "\" stroke-width=\"6\"").concat(z, "></path><path d=\"").concat(d, "\" stroke=\"rgba(255,255,255,0.333)\" stroke-width=\"1.5\" transform=\"translate(-1.5,-1.5)\"").concat(z, "></path>").concat(plug(a)).concat(plug(b));
};
var drag = null, sel = null;
function cables() {
    var s = '';
    if (now)
        IN.forEach(function (_, i) { if (drag && drag.from === i)
            return; if (!plugged(now, i))
            return; var src = srcOf(now, i), o = jackOut(src); if (o)
            s += wire(ctr(o), ctr(jackIn(i)), COL[src], !amtOf(now, i)); });
    if (drag && drag.moved)
        s += wire(ctr(jackOut(drag.src)), drag.at, COL[drag.src]);
    $('cab').innerHTML = s;
    document.querySelectorAll('.h[data-o]').forEach(function (h) { return h.classList.toggle('sel', sel == +h.dataset.o); });
}
var patch = function (i, s, a) {
    if (IN[i][1] == null && s != 7) {
        var h = jackIn(i);
        h.classList.remove('no');
        void h.offsetWidth;
        h.classList.add('no');
        say('VIB only takes LFO 1.', 1);
        return;
    }
    if (IN[i][1] != null)
        want['src' + i] = { t: 's', i: i, v: s };
    var was0 = amtOf(now, i);
    if (a !== undefined || !was0)
        want['m' + i] = { t: 'a', i: i, v: a !== undefined ? a : 25 };
    pump();
    show();
};
var unplug = function (i) { if (IN[i][1] == null)
    want['m' + i] = { t: 'a', i: i, v: 0 };
else
    want['src' + i] = { t: 's', i: i, v: 0 }; pump(); show(); };
rig.addEventListener('pointerdown', function (e) {
    var h = e.target.closest('.h');
    if (!h || !now)
        return;
    e.preventDefault();
    rig.setPointerCapture(e.pointerId);
    if (h.dataset.o) {
        drag = { src: +h.dataset.o, at: toRig(e), start: toRig(e), moved: 0 };
        return;
    }
    var i = +h.dataset.i;
    if (sel != null && !plugged(now, i)) {
        patch(i, sel);
        sel = null;
        cables();
        return;
    }
    drag = plugged(now, i) ? { src: srcOf(now, i), from: i, amt: amtOf(now, i), at: toRig(e), start: toRig(e), moved: 0 } : null;
    sel = null;
    cables();
});
rig.addEventListener('pointermove', function (e) { if (!drag)
    return; drag.at = toRig(e); if (Math.hypot(drag.at[0] - drag.start[0], drag.at[1] - drag.start[1]) > 8)
    drag.moved = 1; if (drag.moved)
    cables(); });
rig.addEventListener('pointerup', function (e) {
    if (!drag)
        return;
    var d = drag;
    drag = null;
    var t = document.elementFromPoint(e.clientX, e.clientY), h = t && t.closest('.h[data-i]'), j = h ? +h.dataset.i : null;
    if (!d.moved) {
        if (d.from !== undefined)
            unplug(d.from);
        else
            sel = sel === d.src ? null : d.src;
        cables();
        return;
    }
    if (d.from !== undefined) {
        if (j === d.from) {
            cables();
            return;
        }
        if (j !== null && (IN[j][1] != null || d.src == 7)) {
            unplug(d.from);
            patch(j, d.src, d.amt);
        }
        else
            unplug(d.from);
    }
    else if (j !== null)
        patch(j, d.src);
    cables();
});
rig.addEventListener('pointercancel', function () { drag = null; cables(); });
function show() { document.querySelectorAll('.k').forEach(knobShow); $('u').disabled = !now || !undoMsgs().length; cables(); }
function openProg(quiet) {
    return __awaiter(this, void 0, void 0, function () {
        var mine, s, e_8;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    mine = ++gen;
                    want = {};
                    item = +$('p').value;
                    keep('prog', $('p').selectedOptions[0].text);
                    $('u').disabled = $('g').disabled = 1;
                    now = null;
                    if (!quiet)
                        say('Reading the program...');
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 3, , 4]);
                    return [4, readProg(item)];
                case 2:
                    s = _b.sent();
                    if (mine != gen)
                        return [2];
                    if (!s.k.length)
                        throw Error('This program has no keygroups.');
                    was = s;
                    now = copy(s);
                    (_a = $('g')).replaceChildren.apply(_a, __spreadArray([new Option(s.k.length > 1 ? "ALL ".concat(s.k.length, " KEYGROUPS") : '1 KEYGROUP', -1)], __read((s.k.length > 1 ? s.k.map(function (_, i) { return new Option('KEYGROUP ' + (i + 1), i); }) : [])), false));
                    $('g').disabled = s.k.length < 2;
                    show();
                    if (!quiet)
                        say('Drag a cable from an output to an input. Tap an input to pull its cable.');
                    return [3, 4];
                case 3:
                    e_8 = _b.sent();
                    if (mine == gen)
                        say(e_8.message, 1);
                    return [3, 4];
                case 4: return [2];
            }
        });
    });
}
$('p').onchange = function () { return openProg(); };
$('g').onchange = function () { return show(); };
$('u').onclick = function () { return __awaiter(void 0, void 0, void 0, function () { var m, e_9; return __generator(this, function (_a) {
    switch (_a.label) {
        case 0:
            want = {};
            m = undoMsgs();
            $('u').disabled = 1;
            _a.label = 1;
        case 1:
            _a.trys.push([1, 3, , 4]);
            return [4, ask(m)];
        case 2:
            _a.sent();
            now = copy(was);
            show();
            say('Back to how it was.');
            return [3, 4];
        case 3:
            e_9 = _a.sent();
            say(e_9.message, 1);
            openProg(1);
            return [3, 4];
        case 4: return [2];
    }
}); }); };
function start() {
    return __awaiter(this, void 0, void 0, function () {
        var a, e_10, l, no_1, k, e_11;
        var _a;
        return __generator(this, function (_b) {
            switch (_b.label) {
                case 0:
                    _b.trys.push([0, 6, , 7]);
                    a = void 0;
                    _b.label = 1;
                case 1:
                    _b.trys.push([1, 3, , 4]);
                    return [4, ask([msg(ch, 2)])];
                case 2:
                    a = _b.sent();
                    return [3, 4];
                case 3:
                    e_10 = _b.sent();
                    throw /No answer/.test(e_10.message) ? Error('The S2000 is there, but SysEx gets no answer. Set its exclusive channel to 1 in GLOBAL.') : e_10;
                case 4:
                    l = names(a[0]);
                    if (!l.length)
                        throw Error('No programs in memory yet. Load a sound first.');
                    return [4, ask(l.map(function (_, i) { return part(ch, 0x27, i, 0, 15, 1); }))];
                case 5:
                    no_1 = (_b.sent()).map(function (m) { return piece(m, 1)[0] + 1; });
                    (_a = $('p')).replaceChildren.apply(_a, __spreadArray([], __read(l.map(function (n, i) { return new Option(no_1[i] + '  ' + n, i); })), false));
                    k = __spreadArray([], __read($('p').options), false).findIndex(function (o) { return o.text == keep('prog'); });
                    $('p').value = Math.max(0, k);
                    $('p').disabled = 0;
                    openProg();
                    return [3, 7];
                case 6:
                    e_11 = _b.sent();
                    say(e_11.message + ' Trying again.', 1);
                    setTimeout(start, 3000);
                    return [3, 7];
                case 7: return [2];
            }
        });
    });
}
var ws;
var held = {}, mc = function () { return Math.max(0, Math.min(15, +(keep('ch') || 0))); }, tx = function (s, n, v) { if (ws && ws.readyState == 1)
    ws.send(new Uint8Array([s | mc(), n, v])); };
(function wsgo() { try {
    ws = new WebSocket('ws://' + location.hostname + ':81/');
    ws.onclose = function () { return setTimeout(wsgo, 1500); };
}
catch (e) { } })();
['C', 'D', 'E', 'F', 'G', 'A', 'B', 'C', 'D', 'E', 'F', 'G'].forEach(function (t, i) {
    var b = document.createElement('button'), n = 48 + [0, 2, 4, 5, 7, 9, 11, 12, 14, 16, 17, 19][i];
    b.textContent = t;
    $('keys').append(b);
    var off = function () { if (held[i]) {
        held[i] = 0;
        tx(0x80, n, 0);
        b.classList.remove('d');
    } };
    b.onpointerdown = function (e) { e.preventDefault(); e.stopPropagation(); b.setPointerCapture(e.pointerId); held[i] = 1; tx(0x90, n, 100); b.classList.add('d'); };
    b.onpointerup = b.onpointercancel = off;
    addEventListener('blur', off);
});
addEventListener('resize', size);
document.oncontextmenu = function (e) { return e.preventDefault(); };
size();
show();
start();
</script><script src=/rs.js></script></html>
)WANAL";
static const char WEB_RSJS[] PROGMEM = R"WRSJS(var __awaiter = (this && this.__awaiter) || function (thisArg, _arguments, P, generator) {
    function adopt(value) { return value instanceof P ? value : new P(function (resolve) { resolve(value); }); }
    return new (P || (P = Promise))(function (resolve, reject) {
        function fulfilled(value) { try { step(generator.next(value)); } catch (e) { reject(e); } }
        function rejected(value) { try { step(generator["throw"](value)); } catch (e) { reject(e); } }
        function step(result) { result.done ? resolve(result.value) : adopt(result.value).then(fulfilled, rejected); }
        step((generator = generator.apply(thisArg, _arguments || [])).next());
    });
};
var __generator = (this && this.__generator) || function (thisArg, body) {
    var _ = { label: 0, sent: function() { if (t[0] & 1) throw t[1]; return t[1]; }, trys: [], ops: [] }, f, y, t, g;
    return g = { next: verb(0), "throw": verb(1), "return": verb(2) }, typeof Symbol === "function" && (g[Symbol.iterator] = function() { return this; }), g;
    function verb(n) { return function (v) { return step([n, v]); }; }
    function step(op) {
        if (f) throw new TypeError("Generator is already executing.");
        while (g && (g = 0, op[0] && (_ = 0)), _) try {
            if (f = 1, y && (t = op[0] & 2 ? y["return"] : op[0] ? y["throw"] || ((t = y["return"]) && t.call(y), 0) : y.next) && !(t = t.call(y, op[1])).done) return t;
            if (y = 0, t) op = [op[0] & 2, t.value];
            switch (op[0]) {
                case 0: case 1: t = op; break;
                case 4: _.label++; return { value: op[1], done: false };
                case 5: _.label++; y = op[1]; op = [0]; continue;
                case 7: op = _.ops.pop(); _.trys.pop(); continue;
                default:
                    if (!(t = _.trys, t = t.length > 0 && t[t.length - 1]) && (op[0] === 6 || op[0] === 2)) { _ = 0; continue; }
                    if (op[0] === 3 && (!t || (op[1] > t[0] && op[1] < t[3]))) { _.label = op[1]; break; }
                    if (op[0] === 6 && _.label < t[1]) { _.label = t[1]; t = op; break; }
                    if (t && _.label < t[2]) { _.label = t[2]; _.ops.push(op); break; }
                    if (t[2]) _.ops.pop();
                    _.trys.pop(); continue;
            }
            op = body.call(thisArg, _);
        } catch (e) { op = [6, e]; y = 0; } finally { f = t = 0; }
        if (op[0] & 5) throw op[1]; return { value: op[0] ? op[1] : void 0, done: true };
    }
};
var __read = (this && this.__read) || function (o, n) {
    var m = typeof Symbol === "function" && o[Symbol.iterator];
    if (!m) return o;
    var i = m.call(o), r, ar = [], e;
    try {
        while ((n === void 0 || n-- > 0) && !(r = i.next()).done) ar.push(r.value);
    }
    catch (error) { e = { error: error }; }
    finally {
        try {
            if (r && !r.done && (m = i["return"])) m.call(i);
        }
        finally { if (e) throw e.error; }
    }
    return ar;
};
var __spreadArray = (this && this.__spreadArray) || function (to, from, pack) {
    if (pack || arguments.length === 2) for (var i = 0, l = from.length, ar; i < l; i++) {
        if (ar || !(i in from)) {
            if (!ar) ar = Array.prototype.slice.call(from, 0, i);
            ar[i] = from[i];
        }
    }
    return to.concat(ar || Array.prototype.slice.call(from));
};
var __values = (this && this.__values) || function(o) {
    var s = typeof Symbol === "function" && Symbol.iterator, m = s && o[s], i = 0;
    if (m) return m.call(o);
    if (o && typeof o.length === "number") return {
        next: function () {
            if (o && i >= o.length) o = void 0;
            return { value: o && o[i++], done: !o };
        }
    };
    throw new TypeError(s ? "Object is not iterable." : "Symbol.iterator is not defined.");
};
(function () {
    if (window.rsOn)
        return;
    window.rsOn = 1;
    var H = function (b) { return b.map(function (x) { return x.toString(16).padStart(2, 0); }).join(''); }, F = function (s) { return (s.match(/../g) || []).map(function (x) { return parseInt(x, 16); }); }, N = function (v, n) { return Array.from({ length: n }, function (_, k) { return v >> 4 * (n - 1 - k) & 15; }); };
    var L = function () {
        var a = [];
        for (var _i = 0; _i < arguments.length; _i++) {
            a[_i] = arguments[_i];
        }
        return __spreadArray(__spreadArray([0xF0, 0x7D, 0x53], __read(a), false), [0xF7], false);
    }, peek = function (sg, at, n) { return L.apply(void 0, __spreadArray(__spreadArray(__spreadArray([4], __read(N(sg, 4)), false), __read(N(at, 4)), false), __read(N(n, 2)), false)); }, poke = function (sg, at, b) { return L.apply(void 0, __spreadArray(__spreadArray(__spreadArray(__spreadArray([3], __read(N(sg, 4)), false), __read(N(at, 4)), false), __read(N(b.length, 2)), false), __read(b.flatMap(function (x) { return N(x, 2); })), false)); };
    var split = function (b) {
        var e_1, _a;
        var r = [];
        var m = null;
        try {
            for (var b_1 = __values(b), b_1_1 = b_1.next(); !b_1_1.done; b_1_1 = b_1.next()) {
                var x = b_1_1.value;
                if (x == 0xF0)
                    m = [];
                if (m)
                    m.push(x);
                if (x == 0xF7 && m) {
                    r.push(m);
                    m = null;
                }
            }
        }
        catch (e_1_1) { e_1 = { error: e_1_1 }; }
        finally {
            try {
                if (b_1_1 && !b_1_1.done && (_a = b_1.return)) _a.call(b_1);
            }
            finally { if (e_1) throw e_1.error; }
        }
        return r;
    };
    var wait = function (ms) { return new Promise(function (r) { return setTimeout(r, ms); }); }, keep = function (k, v) { try {
        if (v === undefined)
            return localStorage[k];
        if (v === null)
            localStorage.removeItem(k);
        else
            localStorage[k] = v;
    }
    catch (e) { } };
    var line = Promise.resolve();
    var sx = function (ms) { return line = line.catch(function () { return 0; }).then(function () { return __awaiter(void 0, void 0, void 0, function () {
        var c, t, a, x, e_2;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    c = new AbortController(), t = setTimeout(function () { return c.abort(); }, 12000);
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 4, 5, 6]);
                    return [4, fetch('/sx', { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: H(ms.flat()), signal: c.signal })];
                case 2:
                    a = _a.sent();
                    return [4, a.text()];
                case 3:
                    x = _a.sent();
                    return [3, 6];
                case 4:
                    e_2 = _a.sent();
                    throw Error('The panel is gone');
                case 5:
                    clearTimeout(t);
                    return [7];
                case 6:
                    if (!a.ok)
                        throw Error(x);
                    return [2, split(F(x))];
            }
        });
    }); }); };
    var data = function (m) { if (!m || m[1] != 0x7D || m[3] != 0x44)
        throw Error('The S2000 did not answer'); var d = m.slice(4, -1); return Array.from({ length: d.length >> 1 }, function (_, i) { return d[2 * i] << 4 | d[2 * i + 1]; }).slice(4); };
    var HI = 0x4000, rd = function (sg, at, n) { return __awaiter(void 0, void 0, void 0, function () { var _a; return __generator(this, function (_b) {
        switch (_b.label) {
            case 0:
                _a = data;
                return [4, sx([peek(sg, at, n)])];
            case 1: return [2, _a.apply(void 0, [(_b.sent())[0]])];
        }
    }); }); };
    var wr = function (sg, at, b) { return __awaiter(void 0, void 0, void 0, function () { var g, _a; return __generator(this, function (_b) {
        switch (_b.label) {
            case 0:
                _a = data;
                return [4, sx([poke(sg, at, b), peek(sg, at, b.length)])];
            case 1:
                g = _a.apply(void 0, [(_b.sent()).pop()]);
                if (g.some(function (v, i) { return v != b[i]; }))
                    throw Error('A setting did not arrive. Try again.');
                return [2];
        }
    }); }); };
    var u32 = function (b, i) { return (b[i] | b[i + 1] << 8 | b[i + 2] << 16 | b[i + 3] << 24) >>> 0; };
    var AK = '0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ#+-.';
    var blk = 0;
    function find() {
        return __awaiter(this, void 0, void 0, function () {
            var ver, vv, d, w, p;
            return __generator(this, function (_a) {
                switch (_a.label) {
                    case 0: return [4, sx([L(5)])];
                    case 1:
                        ver = _a.sent();
                        vv = ver[0];
                        if (!vv || vv[3] != 0x45)
                            throw Error('The S2000 did not answer');
                        d = vv.slice(4, -1), w = (d[0] << 4 | d[1]) << 8 | (d[2] << 4 | d[3]);
                        if (w < 0x49)
                            throw Error('RESAMPLE needs Rosetta 0.49 on the S2000.');
                        return [4, rd(HI, 0x5E, 2)];
                    case 2:
                        p = _a.sent();
                        blk = p[0] | p[1] << 8;
                        if (blk < 0x100 || blk > 0x4400)
                            throw Error('This Rosetta build has no on-board RESAMPLE.');
                        return [2, blk];
                }
            });
        });
    }
    var state = function () { return __awaiter(void 0, void 0, void 0, function () { var g; return __generator(this, function (_a) {
        switch (_a.label) {
            case 0: return [4, rd(HI, blk, 14)];
            case 1:
                g = _a.sent();
                return [2, { st: g[1], why: g[3], words: u32(g, 4), idx: g[12], num: g[13] }];
        }
    }); }); };
    var st = document.createElement('style');
    st.textContent = "#rsb:not(.bar){position:fixed;right:14px;bottom:14px;z-index:99;width:74px;height:74px;border-radius:50%;border:0;\n background:#2a1416;color:#fff;font:700 10px/1.1 \"Helvetica Neue\",Arial,sans-serif;letter-spacing:.5px;box-shadow:0 3px 14px rgba(0,0,0,0.533);display:flex;flex-direction:column;align-items:center;justify-content:center;gap:4px;padding:0}\n #rsb i{width:20px;height:20px;border-radius:50%;background:#e0453a;display:block}#rsb.on:not(.bar){background:#e0453a}#rsb.on i{background:#fff;border-radius:3px;width:16px;height:16px}\n #rsb.on:not(.bar){-webkit-animation:rsp 1.2s ease-in-out infinite;animation:rsp 1.2s ease-in-out infinite}#rsb.bar{--on:#e0453a}@-webkit-keyframes rsp{50%{box-shadow:0 0 0 10px rgba(224,69,58,0.2)}}@keyframes rsp{50%{box-shadow:0 0 0 10px rgba(224,69,58,0.2)}}#rsb:disabled{opacity:.6}\n #rss{position:fixed;right:96px;bottom:22px;z-index:99;max-width:320px;max-width:min(60vw,320px);background:rgba(0,0,0,0.8);color:#fff;font:600 13px/1.3 \"Helvetica Neue\",Arial,sans-serif;padding:8px 10px;border-radius:8px;display:none}\n #rsb:focus-visible{outline:2px solid #fff;outline-offset:3px}\n :where(#rsb.bar){display:inline-flex;align-items:center;gap:6px;font:700 12px/1 \"Helvetica Neue\",Arial,sans-serif;letter-spacing:.5px;padding:9px 12px;border-radius:6px;border:1.5px solid #d23b2e;background:none;color:#d23b2e;cursor:pointer}\n :where(#rsb.bar .led){width:9px;height:9px;border-radius:50%;background:#d23b2e}:where(#rsb.bar.on){background:#d23b2e;color:#fff}:where(#rsb.bar.on .led){background:#fff;border-radius:2px}\n @supports not (display:grid){[id=rsb].bar{display:-webkit-inline-flex;display:inline-flex;-webkit-align-items:center;align-items:center;font:700 12px/1 \"Helvetica Neue\",Arial,sans-serif;letter-spacing:.5px;padding:9px 12px;border-radius:6px;border:1.5px solid #d23b2e;background:none;color:#d23b2e}[id=rsb].bar .led{width:9px;height:9px;border-radius:50%;background:#d23b2e;margin-left:6px}[id=rsb].bar.on{background:#d23b2e;color:#fff}[id=rsb].bar.on .led{background:#fff;border-radius:2px}#rsb:not(.bar) i{margin-bottom:4px}}";
    document.head.appendChild(st);
    var b = document.createElement('button');
    b.id = 'rsb';
    b.setAttribute('aria-label', 'Resample: the S2000 records what it plays into a new sample');
    b.innerHTML = '<i></i><span class=t>RESAMPLE</span>';
    var s = document.createElement('div');
    s.id = 'rss';
    s.setAttribute('role', 'status');
    var slot = document.getElementById('rsslot');
    if (slot) {
        b.className = 'bar';
        b.innerHTML = '<span class=t>RESAMPLE</span><span class=led></span>';
        slot.replaceWith(b);
        s.style.right = '14px';
        document.body.append(s);
    }
    else
        document.body.append(b, s);
    var tT = 0;
    var say = function (t, ms) { s.textContent = t; s.style.display = t ? 'block' : 'none'; clearTimeout(tT); if (ms)
        tT = setTimeout(function () { return s.style.display = 'none'; }, ms); };
    var show = function () { var o = JSON.parse(keep('rs') || 'null'), w = o ? clock(o) : 'RESAMPLE', x = b.querySelector('.t'); b.classList.toggle('on', !!o); if (x.textContent != w)
        x.textContent = w; var l = b.querySelector('.led'); if (l)
        l.classList.toggle('on', !!o); if (b.getAttribute('aria-pressed') != '' + !!o)
        b.setAttribute('aria-pressed', !!o); };
    var clock = function (o) { var t = Math.max(0, (Date.now() - o.t) / 1000 | 0); return 'STOP ' + (t / 60 | 0) + ':' + String(t % 60).padStart(2, 0); };
    setInterval(show, 500);
    show();
    function start() {
        return __awaiter(this, void 0, void 0, function () {
            var g, r, i;
            return __generator(this, function (_a) {
                switch (_a.label) {
                    case 0: return [4, find()];
                    case 1:
                        _a.sent();
                        return [4, state()];
                    case 2:
                        g = _a.sent();
                        if (g.st == 1)
                            throw Error('It is already recording.');
                        return [4, wr(HI, blk + 2, [64])];
                    case 3:
                        _a.sent();
                        return [4, wr(HI, blk + 8, [0, 0, 0, 0])];
                    case 4:
                        _a.sent();
                        return [4, wr(HI, blk, [1])];
                    case 5:
                        _a.sent();
                        i = 0;
                        _a.label = 6;
                    case 6:
                        if (!(i < 20)) return [3, 10];
                        return [4, wait(120)];
                    case 7:
                        _a.sent();
                        return [4, state()];
                    case 8:
                        r = _a.sent();
                        if (r.st == 1 || r.st == 4)
                            return [3, 10];
                        _a.label = 9;
                    case 9:
                        i++;
                        return [3, 6];
                    case 10:
                        if (r.st == 4)
                            throw Error(['', 'Leave the S2000\'s REC page first.', 'Switch REV off first.', 'The S2000 has no room for another sample.'][r.why] || 'The S2000 could not start.');
                        if (r.st != 1)
                            throw Error('The S2000 did not start recording.');
                        keep('rs', JSON.stringify({ t: Date.now(), blk: blk, num: r.num }));
                        say('Recording what the S2000 plays (mono, before the effect). Play! Press again to stop.', 6000);
                        return [2];
                }
            });
        });
    }
    function stop() {
        return __awaiter(this, void 0, void 0, function () {
            var o, r, i;
            return __generator(this, function (_a) {
                switch (_a.label) {
                    case 0:
                        o = JSON.parse(keep('rs') || 'null');
                        if (!o)
                            return [2];
                        blk = o.blk;
                        return [4, wr(HI, blk, [2])];
                    case 1:
                        _a.sent();
                        i = 0;
                        _a.label = 2;
                    case 2:
                        if (!(i < 40)) return [3, 6];
                        return [4, wait(150)];
                    case 3:
                        _a.sent();
                        return [4, state()];
                    case 4:
                        r = _a.sent();
                        if (r.st != 1)
                            return [3, 6];
                        _a.label = 5;
                    case 5:
                        i++;
                        return [3, 2];
                    case 6:
                        keep('rs', null);
                        show();
                        if (r.st == 2)
                            say("Done: RESAMPLE ".concat(String(r.num - 1 || 99).padStart(2, 0), ", ").concat((r.words / 44100).toFixed(1), " s, is sample ").concat(r.idx + 1, " in the S2000's memory. Your sounds stay as they were."), 10000);
                        else if (r.st == 3)
                            say(r.why == 1 ? 'The S2000 was busy (a disk load?) and fell behind: nothing was made.' : r.why == 2 ? 'The S2000 would not file the sample (too many samples?).' : 'Too short (under 0.3 s): nothing was made.', 8000);
                        else
                            say('The S2000 did not answer: press again.', 6000);
                        return [2];
                }
            });
        });
    }
    function watch() {
        return __awaiter(this, void 0, void 0, function () {
            var o, r, e_3;
            return __generator(this, function (_a) {
                switch (_a.label) {
                    case 0:
                        o = JSON.parse(keep('rs') || 'null');
                        if (!o || busy)
                            return [2];
                        _a.label = 1;
                    case 1:
                        _a.trys.push([1, 3, , 4]);
                        blk = o.blk;
                        return [4, state()];
                    case 2:
                        r = _a.sent();
                        if (r.st != 1) {
                            keep('rs', null);
                            show();
                            say(r.st == 2 ? "It filled the free memory: RESAMPLE ".concat(String(r.num - 1 || 99).padStart(2, 0), ", ").concat((r.words / 44100).toFixed(1), " s, is sample ").concat(r.idx + 1, ".") : 'Recording stopped.', 10000);
                        }
                        return [3, 4];
                    case 3:
                        e_3 = _a.sent();
                        return [3, 4];
                    case 4: return [2];
                }
            });
        });
    }
    var busy = 0;
    setInterval(watch, 3000);
    b.onclick = function () { return __awaiter(void 0, void 0, void 0, function () {
        var e_4;
        return __generator(this, function (_a) {
            switch (_a.label) {
                case 0:
                    busy = 1;
                    b.disabled = true;
                    _a.label = 1;
                case 1:
                    _a.trys.push([1, 6, 7, 8]);
                    if (!keep('rs')) return [3, 3];
                    return [4, stop()];
                case 2:
                    _a.sent();
                    return [3, 5];
                case 3:
                    say('Starting...');
                    return [4, start()];
                case 4:
                    _a.sent();
                    _a.label = 5;
                case 5: return [3, 8];
                case 6:
                    e_4 = _a.sent();
                    say(e_4.message, 8000);
                    return [3, 8];
                case 7:
                    busy = 0;
                    b.disabled = false;
                    show();
                    return [7];
                case 8: return [2];
            }
        });
    }); };
})();
)WRSJS";
