'use strict';
AV.pages = {
  landing(root) {
    root.innerHTML = `
    <section class="hero">
      <h1>See Algorithms. Understand Intelligence.</h1>
      <p>AlgoVision shows how ${AV.algorithms.length} algorithms work, one step at a time. The algorithms are written in C++ and run in your browser using WebAssembly.</p>
      <div class="row center">
        <a class="btn primary" href="#/algo/bubble">Get Started</a>
        <a class="btn" href="#/dashboard">Explore Algorithms</a>
      </div>
      <div class="card preview"><div class="bars" id="preview" aria-hidden="true"></div><small>Preview: Quick Sort</small></div>
    </section>
    <section><h2>Features</h2><ul>
      <li>Play, pause, step forward and step backward through every run</li>
      <li>Give your own input: arrays, grids, puzzle settings, messages and keys</li>
      <li>Read the explanation, complexity and pseudocode beside each animation</li>
    </ul></section>
    <section><h2>Supported algorithms</h2><div class="grid">
      ${Object.entries(AV.categories).map(([key, title]) => `<div class="card"><h3>${title}</h3><ul>${AV.algorithms.filter((a) => a.category === key).map((a) => `<li><a href="#/algo/${a.id}">${a.name}</a></li>`).join('')}</ul></div>`).join('')}
    </div></section>
    <section><h2>Technology stack</h2><p>C++17, WebAssembly (Emscripten), JavaScript, HTML5 and CSS3.</p></section>
    <footer><p>Developed by Jainish · MIT License · <a href="https://github.com/jainishfrrr" rel="noopener">GitHub</a></p></footer>`;

    const bars = AV.$('#preview', root);
    const values = Array.from({ length: 18 }, (_, i) => (i + 1) * 5);
    values.sort(() => Math.random() - 0.5);
    const still = matchMedia('(prefers-reduced-motion: reduce)').matches;
    const player = new AV.Player((event, p) => {
      bars.innerHTML = event.array.map((v, i) => `<i class="${event.sorted.includes(i) ? 'sorted' : event.indices.includes(i) ? event.type : ''}" style="height:${v}%"></i>`).join('');
      if (!still && p.atEnd && p.timer === null && p.index > 0) p.timer = setTimeout(() => p.play(), 1500);
    });
    player.load(AV.engine.sort('quick', values).events);
    if (!still) player.play();
    else player.step(player.events.length);
    return () => player.stop();
  },

  dashboard(root) {
    const count = (c) => AV.algorithms.filter((a) => a.category === c).length;
    const done = AV.store.get('done', []).filter(AV.find);
    const recent = AV.store.get('recent', []).map(AV.find).filter(Boolean);
    const progress = (label, total, finished) => `<label class="meter"><span>${label}</span><span>${finished} of ${total}</span><progress max="${total}" value="${finished}"></progress></label>`;

    root.innerHTML = `<h1>Dashboard</h1>
    <div class="stats">${AV.stat('Total algorithms', 'n-all', AV.algorithms.length)}
      ${Object.entries(AV.categories).map(([k, v]) => AV.stat(v, `n-${k}`, count(k))).join('')}</div>
    <div class="info">
      <article class="card"><h2>Learning progress</h2>
        ${progress('Overall', AV.algorithms.length, done.length)}
        ${Object.entries(AV.categories).map(([k, v]) => progress(v, count(k), done.filter((id) => AV.find(id).category === k).length)).join('')}
        <p class="hint">An algorithm counts once you reach the last step of a run.</p></article>
      <article class="card"><h2>Recently explored</h2>
        ${recent.length ? `<ul class="recent">${recent.map((a) => `<li><a href="#/algo/${a.id}">${a.name}</a></li>`).join('')}</ul>`
          : '<p class="empty">Nothing yet. Open any algorithm below and it will appear here.</p>'}</article>
    </div>
    <h2>Quick access</h2>
    <div class="row filters">
      <input type="search" id="query" placeholder="Search algorithms…" aria-label="Search algorithms">
      ${[['all', 'All'], ...Object.entries(AV.categories)].map(([k, v]) => `<button class="btn chip" data-cat="${k}" aria-pressed="${k === 'all'}">${v}</button>`).join('')}
    </div>
    <div class="grid" id="cards"></div>`;

    let category = 'all';
    const show = () => {
      const q = AV.$('#query', root).value.trim().toLowerCase();
      const matches = AV.algorithms.filter((a) => (category === 'all' || a.category === category) && ` ${a.name} ${a.summary}`.toLowerCase().replace(/[^a-z0-9*]+/g, ' ').includes(` ${q.replace(/[^a-z0-9*]+/g, ' ')}`));
      AV.$('#cards', root).innerHTML = matches.length ? matches.map(AV.card).join('') : '<p class="empty">No algorithm matches. Try another word or category.</p>';
    };
    AV.$('#query', root).addEventListener('input', show);
    AV.$$('[data-cat]', root).forEach((b) => b.addEventListener('click', () => {
      category = b.dataset.cat;
      AV.$$('[data-cat]', root).forEach((x) => x.setAttribute('aria-pressed', String(x === b)));
      show();
    }));
    show();
  },
};

// Title and algorithm tabs shared by all visualizer pages.
AV.visualizerHead = (a) => `<h1>${a.name}</h1>
  <nav class="tabs" aria-label="${AV.categories[a.category]} algorithms">
    ${AV.algorithms.filter((x) => x.category === a.category).map((x) => `<a href="#/algo/${x.id}" ${x.id === a.id ? 'aria-current="page"' : ''}>${x.name}</a>`).join('')}
  </nav>`;
