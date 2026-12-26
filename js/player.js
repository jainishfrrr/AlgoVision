'use strict';
// Steps through a list of events. A single timer exists at any moment,
// and every control cancels it first, so animations can never overlap.
AV.Player = class {
  constructor(onRender) {
    this.onRender = onRender;
    this.events = [];
    this.index = 0;
    this.speed = 5;
    this.timer = null;
  }
  get playing() { return this.timer !== null; }
  get atEnd() { return this.index >= this.events.length - 1; }
  get delay() { return Math.round(900 * 0.6 ** (this.speed - 1)); }

  load(events) { this.stop(); this.events = events; this.index = 0; this.render(); }
  stop() { clearTimeout(this.timer); this.timer = null; }
  pause() { this.stop(); this.render(); }
  play() {
    if (!this.events.length) return;
    this.stop();
    if (this.atEnd) this.index = 0;
    const tick = () => {
      this.index += 1;
      this.timer = this.atEnd ? null : setTimeout(tick, this.delay);
      this.render();
    };
    this.timer = setTimeout(tick, this.delay);
    this.render();
  }
  toggle() { if (this.playing) this.pause(); else this.play(); }
  step(direction) {
    this.stop();
    this.index = Math.max(0, Math.min(this.events.length - 1, this.index + direction));
    this.render();
  }
  reset() { this.stop(); this.index = 0; this.render(); }
  setSpeed(speed) {
    this.speed = speed;
    if (this.playing) this.play(); // restart the pending timer at the new pace
  }
  render() { this.onRender(this.events[this.index], this); }
};
