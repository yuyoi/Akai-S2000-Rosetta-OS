// TESTS ONLY: makes a new Chrome look like an old one (Chrome 30, Android 4.x) to the page, by taking away what old ones lack.
// The emu pages (build/web/emu) load this first, then compat.js has to put it all back. Their CSS is cut down the same way by oldweb.js.
(function () {
  var W = window;
  function del(o, names) { if (!o) return; names.split(' ').forEach(function (n) { try { delete o[n]; } catch (e) {} if (n in o) try { Object.defineProperty(o, n, { value: undefined, configurable: true, writable: true }); } catch (e) {} }); }
  W.__real = { PointerEvent: W.PointerEvent, Promise: W.Promise, fetch: W.fetch };
  del(W, 'Symbol Map Set WeakMap WeakSet Promise fetch AbortController AbortSignal PointerEvent ResizeObserver IntersectionObserver TextDecoder TextEncoder URLSearchParams queueMicrotask structuredClone');
  del(Array, 'from of'); del(Array.prototype, 'includes find findIndex findLast findLastIndex fill flat flatMap at keys values entries');
  del(String.prototype, 'includes startsWith endsWith repeat padStart padEnd trimStart trimEnd replaceAll at codePointAt');
  del(Number, 'isFinite isNaN isInteger EPSILON parseFloat parseInt');
  del(Math, 'trunc sign log2 log10 log1p expm1 cbrt hypot tanh sinh cosh fround clz32');
  del(Object, 'assign entries values fromEntries is');
  var TA = Object.getPrototypeOf(Uint8Array.prototype); del(TA, 'slice map filter fill forEach indexOf lastIndexOf join reduce reduceRight every some find findIndex includes reverse sort at'); del(Object.getPrototypeOf(Uint8Array), 'from of');
  del(Element.prototype, 'matches closest toggleAttribute append prepend replaceChildren replaceWith before after scrollTo scrollBy setPointerCapture releasePointerCapture hasPointerCapture');
  del(NodeList.prototype, 'forEach'); del(DOMTokenList.prototype, 'replace'); del(KeyboardEvent.prototype, 'key code'); del(HTMLCanvasElement.prototype, 'toBlob');
  var P = 'onpointerdown onpointermove onpointerup onpointercancel onpointerover onpointerout onpointerenter onpointerleave ongotpointercapture onlostpointercapture onpointerrawupdate';
  del(HTMLElement.prototype, P); del(SVGElement.prototype, P); del(Document.prototype, P); del(Window.prototype, P); del(W, P);
  if (W.AudioContext) { W.webkitAudioContext = W.AudioContext; del(W, 'AudioContext'); }
  // old Web Audio wanted a time in start()/stop(): make a bare call fail here like it does there
  [W.OscillatorNode, W.AudioBufferSourceNode, W.ConstantSourceNode].forEach(function (C) { if (!C) return; var P = C.prototype, s0 = P.start, s1 = P.stop;
    P.start = function () { if (!arguments.length) throw new TypeError("Failed to execute 'start' on 'OscillatorNode': 1 argument required, but only 0 present."); return s0.apply(this, arguments); };
    P.stop = function () { if (!arguments.length) throw new TypeError("Failed to execute 'stop': 1 argument required, but only 0 present."); return s1.apply(this, arguments); }; });
  var sup = CSS.supports; CSS.supports = function (a, b) { var s = a + ' ' + (b || ''); if (/--|grid|aspect-ratio|\bgap\b|inset|touch-action|^transform|user-select|conic|color-mix|:where|:has/.test(s)) return false; return sup.apply(CSS, arguments); };
  var rect = Element.prototype.getBoundingClientRect; Element.prototype.getBoundingClientRect = function () { var r = rect.call(this); return { left: r.left, top: r.top, right: r.right, bottom: r.bottom, width: r.width, height: r.height }; };
  // a pretend mouse event never comes after a touch in tests; the 300 ms tap delay is not copied either
})();
