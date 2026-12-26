'use strict';
// Small shared helpers and reusable pieces.
AV.$ = (selector, root = document) => root.querySelector(selector);
AV.$$ = (selector, root = document) => [...root.querySelectorAll(selector)];

// Storage can be unavailable (private windows, file://), so never depend on it.
AV.store = {
  get(key, fallback) {
    try { return JSON.parse(localStorage.getItem(`av-${key}`)) ?? fallback; } catch { return fallback; }
  },
  set(key, value) {
    try { localStorage.setItem(`av-${key}`, JSON.stringify(value)); } catch { /* optional */ }
  },
};
AV.remember = (key, id, limit = 99) => {
  const list = AV.store.get(key, []).filter((x) => x !== id && AV.find(x));
  AV.store.set(key, [id, ...list].slice(0, limit));
};

AV.escape = (text) => String(text).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));

AV.random = (min, max) => min + Math.floor(Math.random() * (max - min + 1));

// Returns a list of integers or throws a message fit to show the user.
AV.parseValues = (text) => {
  const parts = text.trim().split(/[\s,]+/).filter(Boolean);
  if (!parts.length) throw new Error('Enter at least one number.');
  if (parts.length > 100) throw new Error('Use at most 100 numbers.');
  return parts.map((part) => {
    const value = Number(part);
    if (!/^-?\d+$/.test(part) || value < -999 || value > 999) {
      throw new Error(`"${part.slice(0, 12)}" is not a whole number from -999 to 999.`);
    }
    return value;
  });
};

AV.card = (a) => `<a class="card algo-card" href="#/algo/${a.id}">
  <span class="tag ${a.category}">${AV.categories[a.category]}</span>
  <h3>${a.name}</h3><p>${a.summary}</p><small>Average ${a.average}</small></a>`;

AV.stat = (label, id, value = '0') => `<div class="stat"><span>${label}</span><strong id="${id}">${value}</strong></div>`;

AV.controls = () => `<div class="controls" role="group" aria-label="Playback">
  <button class="btn" data-act="reset" title="Reset (R)">⟲ Reset</button>
  <button class="btn" data-act="back" title="Step backward (←)">◀ Step</button>
  <button class="btn primary" data-act="play" title="Play or pause (Space)">▶ Play</button>
  <button class="btn" data-act="next" title="Step forward (→)">Step ▶</button>
  <label class="range">Speed <input type="range" id="speed" min="1" max="10" value="5"></label>
  <span class="progress-text" id="step-count"></span>
</div>
<p class="message" id="message" aria-live="polite"></p>
<p class="error" id="error" role="alert" hidden></p>`;

AV.bindControls = (root, player) => {
  const actions = { reset: () => player.reset(), back: () => player.step(-1), play: () => player.toggle(), next: () => player.step(1) };
  AV.$$('[data-act]', root).forEach((b) => b.addEventListener('click', actions[b.dataset.act]));
  player.speed = Number(AV.$('#speed', root).value);
  AV.$('#speed', root).addEventListener('input', (e) => player.setSpeed(Number(e.target.value)));
};

// Updates everything that every visualizer shares.
AV.renderShared = (root, algorithm, event, player) => {
  const has = Boolean(event);
  const play = AV.$('[data-act="play"]', root);
  play.textContent = player.playing ? '❚❚ Pause' : player.atEnd && has ? '↻ Replay' : player.index > 0 ? '▶ Resume' : '▶ Play';
  play.disabled = !has;
  AV.$('[data-act="back"]', root).disabled = !has || player.index === 0;
  AV.$('[data-act="reset"]', root).disabled = !has || player.index === 0;
  AV.$('[data-act="next"]', root).disabled = !has || player.atEnd;
  AV.$('#step-count', root).textContent = has ? `Step ${player.index} / ${player.events.length - 1}` : '';
  AV.$('#message', root).textContent = has ? event.message : '';
  AV.$$('.code li', root).forEach((li, i) => li.classList.toggle('on', has && i === event.line));
  if (has && player.atEnd) AV.remember('done', algorithm.id);
};

AV.showError = (root, message) => {
  const box = AV.$('#error', root);
  box.textContent = message;
  box.hidden = !message;
};

AV.infoPanel = (a) => `<section class="info">
  <article class="card">
    <h2>About ${a.name}</h2><p>${a.summary}</p>
    <h3>How it works</h3><p>${a.how}</p>
    <h3>Step by step</h3><ol>${a.steps.map((s) => `<li>${s}</li>`).join('')}</ol>
    <h3>Practical uses</h3><ul>${a.uses.map((s) => `<li>${s}</li>`).join('')}</ul>
  </article>
  <div>
    <article class="card">
      <h2>Complexity</h2>
      <dl class="complexity">
        <dt>Best case</dt><dd>${a.best}</dd><dt>Average case</dt><dd>${a.average}</dd>
        <dt>Worst case</dt><dd>${a.worst}</dd><dt>Space</dt><dd>${a.space}</dd>
      </dl>
      <p class="hint">${{ graph: 'V = cells, E = connections between cells. ', sorting: 'n = number of values. ', searching: 'n = number of values. ', cipher: 'n = text length. ' }[a.category] || ''}${a.note || ''}</p>
    </article>
    <article class="card"><h2>Pseudocode</h2><ol class="code">${a.code.map((l) => `<li>${l.replace(/</g, '&lt;')}</li>`).join('')}</ol></article>
  </div>
</section>`;
