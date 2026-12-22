// TESTS ONLY, with build/web/emu pages: a test's "new PointerEvent(...)" becomes the touch events an old tablet sends,
// so the pointer shim in compat.js is what turns them back into pointer events for the page.
(function () {
  if (!window.__pointerShim) return;
  var start = {}, live = {}, n = 0;
  var MAP = { pointerdown: 'touchstart', pointermove: 'touchmove', pointerup: 'touchend', pointercancel: 'touchcancel' };
  window.PointerEvent = function (type, o) { o = o || {}; return { __pe: true, type: type, o: o }; };
  var real = EventTarget.prototype.dispatchEvent;
  EventTarget.prototype.dispatchEvent = function (e) {
    if (!e || !e.__pe) return real.call(this, e);
    var tt = MAP[e.type]; if (!tt) return true;
    var o = e.o, id = o.pointerId == null ? 1 : o.pointerId;
    if (tt == 'touchstart') { start[id] = this.nodeType ? this : document.elementFromPoint(o.clientX, o.clientY); live[id] = 100 + (n++); }
    var target = start[id] || document.elementFromPoint(o.clientX, o.clientY) || document.body;
    var t = new Touch({ identifier: live[id] == null ? 99 : live[id], target: target, clientX: o.clientX || 0, clientY: o.clientY || 0, pageX: o.clientX || 0, pageY: o.clientY || 0, screenX: o.clientX || 0, screenY: o.clientY || 0 });
    var others = Object.keys(start).filter(function (k) { return k != id && tt != 'touchstart'; }).map(function (k) { return new Touch({ identifier: live[k], target: start[k], clientX: 0, clientY: 0 }); });
    var ev = new TouchEvent(tt, { bubbles: true, cancelable: true, touches: tt == 'touchend' || tt == 'touchcancel' ? others : others.concat([t]), targetTouches: [t], changedTouches: [t] });
    var r = real.call(target, ev);
    if (tt == 'touchend' || tt == 'touchcancel') { delete start[id]; delete live[id]; }
    return r;
  };
})();
