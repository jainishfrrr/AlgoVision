'use strict';
// Grid editor and path finding animation.
AV.gridState = null; // kept while switching algorithms, so they can be compared

AV.createGrid = () => {
  const narrow = window.innerWidth < 700;
  const cols = narrow ? 13 : 29; // odd sizes suit the maze generator
  const rows = narrow ? 19 : 17;
  const at = (r, c) => r * cols + c;
  return { rows, cols, cells: Array(rows * cols).fill('.'), start: at(1, 1), goal: at(rows - 2, cols - 2) };
};

// Randomised depth-first carving, plus a few extra openings to create alternative routes.
AV.makeMaze = (g) => {
  g.cells.fill('#');
  const open = (r, c) => { g.cells[r * g.cols + c] = '.'; };
  const stack = [[1, 1]];
  open(1, 1);
  while (stack.length) {
    const [r, c] = stack[stack.length - 1];
    const next = [[-2, 0], [2, 0], [0, -2], [0, 2]]
      .map(([dr, dc]) => [r + dr, c + dc])
      .filter(([y, x]) => y > 0 && x > 0 && y < g.rows - 1 && x < g.cols - 1 && g.cells[y * g.cols + x] === '#');
    if (!next.length) { stack.pop(); continue; }
    const [y, x] = next[AV.random(0, next.length - 1)];
    open((r + y) / 2, (c + x) / 2);
    open(y, x);
    stack.push([y, x]);
  }
  for (let r = 1; r < g.rows - 1; r += 1) {
    for (let c = 1; c < g.cols - 1; c += 1) {
      if ((r + c) % 2 === 1 && Math.random() < 0.08) open(r, c);
    }
  }
  g.start = g.cols + 1;
  g.goal = (g.rows - 2) * g.cols + g.cols - 2;
};

AV.pages.graph = (root, algorithm) => {
  AV.gridState = AV.gridState || AV.createGrid();
  const g = AV.gridState;
  let tool = 'wall';
  let run = null;
  let cursor = g.start;
  const tools = [['wall', '■ Wall'], ['weight', '▲ Weight (cost 5)'], ['erase', '⌫ Erase'], ['start', 'S Start'], ['goal', 'D Destination']];

  root.innerHTML = `${AV.visualizerHead(algorithm)}
  <section class="card stage">
    <div class="row" role="group" aria-label="Drawing tool">
      ${tools.map(([id, label]) => `<button class="btn chip" data-tool="${id}" aria-pressed="${id === tool}">${label}</button>`).join('')}
    </div>
    <div class="row"><button class="btn" id="maze">🧩 Random maze</button><button class="btn" id="clear">Reset grid</button></div>
    <p class="hint">Click or drag to draw. Keyboard: arrows move, Enter applies the tool.${['bfs', 'dfs'].includes(algorithm.id) ? ' This algorithm ignores weights when choosing a route.' : ''}</p>
    <div class="maze" id="grid" role="grid" aria-label="Path finding grid" style="--cols:${g.cols}">
      ${Array.from({ length: g.rows }, (_, r) => `<div role="row">${Array.from({ length: g.cols }, (_, c) => `<button role="gridcell" tabindex="-1" data-i="${r * g.cols + c}"></button>`).join('')}</div>`).join('')}
    </div>
    <div class="legend"><span class="frontier">Queued</span><span class="visit">Visited</span><span class="path">Path</span></div>
    ${AV.controls()}
    <div class="stats">${AV.stat('Visited cells', 'visited')}${AV.stat('Path length', 'length', '–')}${AV.stat('Path cost', 'cost', '–')}
      <div class="stat" title="Average C++ run time with event recording switched off"><span>Engine time ⓘ</span><strong id="time">–</strong></div></div>
  </section>${AV.infoPanel(algorithm)}`;

  const grid = AV.$('#grid', root);
  const cells = AV.$$('[data-i]', grid);
  const names = { '.': 'open', '#': 'wall', w: 'weight' };

  const player = new AV.Player((event, p) => {
    AV.renderShared(root, algorithm, event, p);
    const marks = new Map();
    let visited = 0;
    for (let k = 0; k <= p.index && k < p.events.length; k += 1) {
      const { type, indices } = p.events[k];
      if (type === 'visit') visited += 1;
      indices.forEach((i) => marks.set(i, type));
    }
    cells.forEach((cell, i) => {
      const role = i === g.start ? 'start' : i === g.goal ? 'goal' : '';
      const kind = g.cells[i] === '#' ? 'wall' : g.cells[i] === 'w' ? 'weight' : '';
      cell.className = `${kind} ${marks.get(i) || ''} ${role}`;
      cell.textContent = role === 'start' ? 'S' : role === 'goal' ? 'D' : kind === 'weight' ? '▲' : '';
      cell.setAttribute('aria-label', `Row ${Math.floor(i / g.cols) + 1}, column ${(i % g.cols) + 1}: ${role || names[g.cells[i]]}`);
    });
    const finished = event && (event.type === 'found' || event.type === 'notfound');
    AV.$('#visited', root).textContent = visited;
    AV.$('#length', root).textContent = finished ? (run.pathLength < 0 ? 'No path' : run.pathLength) : '–';
    AV.$('#cost', root).textContent = finished && run.pathLength >= 0 ? run.cost : '–';
  });

  const compute = () => {
    AV.showError(root, '');
    try {
      run = AV.engine.graph(algorithm.id, g);
      player.load(run.events);
      AV.$('#time', root).textContent = `${run.micros.toFixed(2)} µs`;
    } catch (error) { AV.showError(root, error.message); player.load([]); }
  };

  const apply = (i) => {
    if (tool === 'start' || tool === 'goal') {
      if (i === (tool === 'start' ? g.goal : g.start)) return;
      g[tool] = i;
      g.cells[i] = '.';
    } else {
      if (i === g.start || i === g.goal) return;
      g.cells[i] = { wall: '#', weight: 'w', erase: '.' }[tool];
    }
    compute();
  };
  const focusCell = (i) => {
    cells[cursor].tabIndex = -1;
    cursor = i;
    cells[i].tabIndex = 0;
  };
  focusCell(cursor);

  let drawing = false;
  const cellAt = (e) => document.elementFromPoint(e.clientX, e.clientY)?.closest('#grid [data-i]');
  let last = -1;
  const draw = (e) => {
    const cell = cellAt(e);
    if (cell && Number(cell.dataset.i) !== last) { last = Number(cell.dataset.i); focusCell(last); apply(last); }
  };
  grid.addEventListener('pointerdown', (e) => { drawing = true; last = -1; grid.setPointerCapture(e.pointerId); draw(e); });
  grid.addEventListener('pointermove', (e) => { if (drawing) draw(e); });
  ['pointerup', 'pointercancel'].forEach((name) => grid.addEventListener(name, () => { drawing = false; }));
  grid.addEventListener('keydown', (e) => {
    const move = { ArrowUp: -g.cols, ArrowDown: g.cols, ArrowLeft: -1, ArrowRight: 1 }[e.key];
    if (move) {
      const next = cursor + move;
      const sameRow = Math.floor(next / g.cols) === Math.floor(cursor / g.cols);
      if (next >= 0 && next < cells.length && (Math.abs(move) !== 1 || sameRow)) { focusCell(next); cells[next].focus(); }
    } else if (e.key === 'Enter' || e.key === ' ') apply(cursor);
    else return;
    e.preventDefault();
    e.stopPropagation();
  });

  AV.$$('[data-tool]', root).forEach((b) => b.addEventListener('click', () => {
    tool = b.dataset.tool;
    AV.$$('[data-tool]', root).forEach((x) => x.setAttribute('aria-pressed', String(x === b)));
  }));
  AV.$('#maze', root).addEventListener('click', () => { AV.makeMaze(g); compute(); });
  AV.$('#clear', root).addEventListener('click', () => {
    g.cells.fill('.');
    g.start = g.cols + 1;
    g.goal = (g.rows - 2) * g.cols + g.cols - 2;
    compute();
  });

  AV.bindControls(root, player);
  compute();
  return { player };
};
