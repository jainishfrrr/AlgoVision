'use strict';
// Sorting and searching share this page: both animate an array of bars.
AV.arraySettings = { values: null, size: 18 }; // kept while switching algorithms

AV.pages.array = (root, algorithm) => {
  const searching = algorithm.category === 'searching';
  const writes = algorithm.id === 'merge' ? 'Writes' : 'Swaps';
  const settings = AV.arraySettings;
  const randomValues = () => Array.from({ length: settings.size }, () => AV.random(5, 99));
  settings.values = settings.values || randomValues();
  let target = settings.values[AV.random(0, settings.values.length - 1)];
  let micros = 0;

  root.innerHTML = `${AV.visualizerHead(algorithm)}
  <section class="card stage">
    <form class="row inputs" id="form" novalidate>
      <label class="grow">Your values <input id="values" inputmode="text" autocomplete="off" placeholder="e.g. 42, 7, 19, 3"></label>
      ${searching ? '<label>Target <input id="target" inputmode="text" size="5"></label>' : ''}
      <button class="btn primary">Apply</button>
      <button type="button" class="btn" id="random">🎲 Random</button>
      <label class="range">Size <span id="size-label">${settings.size}</span> <input type="range" id="size" min="5" max="100" value="${settings.size}"></label>
    </form>
    <div class="bars tall" id="bars" role="img"></div>
    <div class="legend"><span class="compare">Compared</span>${searching ? '<span class="found">Found</span><span class="dim">Ruled out</span>' : `<span class="swap">${writes === 'Writes' ? 'Written' : 'Swapped'}</span><span class="sorted">Sorted</span>`}</div>
    ${AV.controls()}
    <div class="stats">
      ${AV.stat(searching ? 'Iterations' : 'Comparisons', 'comparisons')}
      ${searching ? AV.stat('Result', 'result', '–') : AV.stat(writes, 'swaps')}
      <div class="stat" title="Average C++ run time with event recording switched off"><span>Engine time ⓘ</span><strong id="time">–</strong></div>
    </div>
  </section>${AV.infoPanel(algorithm)}`;

  const bars = AV.$('#bars', root);
  const player = new AV.Player((event, p) => {
    AV.renderShared(root, algorithm, event, p);
    if (!event) { bars.innerHTML = '<p class="empty">Enter some numbers or press Random.</p>'; return; }
    const { array, indices, sorted, type } = event;
    const min = Math.min(0, ...array);
    const span = Math.max(1, Math.max(...array) - min);
    const done = new Set(sorted);
    const [mid, low, high] = indices;
    bars.classList.toggle('labelled', array.length <= 20);
    bars.setAttribute('aria-label', `Array: ${array.join(', ')}`);
    bars.innerHTML = array.map((value, i) => {
      let state = done.has(i) ? 'sorted' : '';
      if (indices.includes(i) && type !== 'sorted') state = type === 'write' ? 'swap' : type;
      if (searching && algorithm.id === 'binary' && type === 'compare') state = i === mid ? 'compare' : i < low || i > high ? 'dim' : '';
      return `<i class="${state}" style="height:${4 + 96 * (value - min) / span}%"><em>${value}</em></i>`;
    }).join('');
    AV.$('#comparisons', root).textContent = event.comparisons;
    if (searching) {
      AV.$('#result', root).textContent = type === 'found' ? `Index ${mid}` : type === 'notfound' ? 'Not found' : '–';
    } else AV.$('#swaps', root).textContent = event.swaps;
    AV.$('#time', root).textContent = micros < 1000 ? `${micros.toFixed(2)} µs` : `${(micros / 1000).toFixed(2)} ms`;
  });

  const run = () => {
    AV.showError(root, '');
    try {
      const result = searching ? AV.engine.search(algorithm.id, settings.values, target) : AV.engine.sort(algorithm.id, settings.values);
      micros = result.micros;
      player.load(result.events);
    } catch (error) { AV.showError(root, error.message); player.load([]); }
  };
  const fill = () => {
    AV.$('#values', root).value = settings.values.join(', ');
    if (searching) AV.$('#target', root).value = target;
  };
  const randomise = () => {
    settings.values = randomValues();
    target = settings.values[AV.random(0, settings.values.length - 1)];
    fill(); run();
  };

  AV.$('#form', root).addEventListener('submit', (e) => {
    e.preventDefault();
    try {
      const values = AV.parseValues(AV.$('#values', root).value);
      if (searching) {
        const wanted = AV.parseValues(AV.$('#target', root).value);
        if (wanted.length !== 1) throw new Error('Enter exactly one target number.');
        [target] = wanted;
      }
      settings.values = values;
      run();
    } catch (error) {
      player.pause();
      AV.showError(root, error.message); // keep the last valid run on screen
    }
  });
  AV.$('#random', root).addEventListener('click', randomise);
  AV.$('#size', root).addEventListener('input', (e) => {
    settings.size = Number(e.target.value);
    AV.$('#size-label', root).textContent = settings.size;
    randomise();
  });

  AV.bindControls(root, player);
  fill(); run();
  return { player };
};
