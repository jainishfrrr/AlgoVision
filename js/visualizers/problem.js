'use strict';
// One page for every table, board and text problem: C++ sends the panels, this draws them.
AV.pages.problem = (root, algorithm) => {
  const control = (field, i) => `<label class="${field.options ? '' : 'grow'}">${field.label}
    ${field.options
      ? `<select data-field="${i}">${field.options.map((o) => `<option ${o === field.value ? 'selected' : ''}>${o}</option>`).join('')}</select>`
      : `<input data-field="${i}" value="${field.value}" autocomplete="off">`}</label>`;

  root.innerHTML = `${AV.visualizerHead(algorithm)}
  <section class="card stage">
    <form class="row inputs" id="form" novalidate>
      ${algorithm.fields.map(control).join('')}
      <button class="btn primary">Run</button>
    </form>
    <div id="view" class="view"></div>
    ${AV.controls()}
    <div class="stats">
      <div class="stat wide"><span>Answer</span><strong id="answer">–</strong></div>
      <div class="stat" title="Average C++ run time with event recording switched off"><span>Engine time ⓘ</span><strong id="time">–</strong></div>
    </div>
  </section>${AV.infoPanel(algorithm)}`;
  AV.$('#speed', root).value = 3;

  const box = AV.$('#view', root);
  let run = null;
  const cell = ([text, state]) => `<td class="${state}">${AV.escape(text)}</td>`;
  const player = new AV.Player((event, p) => {
    AV.renderShared(root, algorithm, event, p);
    if (!event) {
      box.innerHTML = '<p class="empty">Nothing to show. Fix the input and press Run.</p>';
      AV.$('#answer', root).textContent = AV.$('#time', root).textContent = '–';
      return;
    }
    box.innerHTML = event.view.map((panel) => `<figure><figcaption>${AV.escape(panel.title)}</figcaption>
      <div class="scroll" tabindex="0"><table>${panel.rows.map((row) => `<tr>${row.map(cell).join('')}</tr>`).join('')}</table></div></figure>`).join('');
    // keep the highlighted cell visible inside wide tables, without moving the page
    AV.$$('.scroll', box).forEach((pane) => {
      const hot = AV.$('.cur', pane);
      if (hot) pane.scrollLeft = hot.offsetLeft - pane.clientWidth / 2;
    });
    // the answer appears only once the animation reaches the end
    AV.$('#answer', root).textContent = p.atEnd ? run.result : '–';
    AV.$('#time', root).textContent = run.micros < 1000 ? `${run.micros.toFixed(2)} µs` : `${(run.micros / 1000).toFixed(2)} ms`;
  });

  const compute = () => {
    AV.showError(root, '');
    try {
      run = AV.engine.problem(algorithm.id, AV.$$('[data-field]', root).map((e) => e.value.replace(/\n/g, ' ').trim()));
      player.load(run.events);
    } catch (error) { player.load([]); AV.showError(root, error.message); }
  };
  AV.$('#form', root).addEventListener('submit', (e) => { e.preventDefault(); compute(); });
  AV.bindControls(root, player);
  compute();
  return { player };
};
