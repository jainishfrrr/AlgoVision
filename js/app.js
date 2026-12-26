'use strict';
// Startup, routing, theme and global keyboard shortcuts.
(() => {
  const main = AV.$('#main');
  const nav = AV.$('#nav');
  const menu = AV.$('#menu-btn');
  let cleanup = () => {};
  let active = null; // player of the visualizer on screen

  const setMenu = (open) => { nav.classList.toggle('open', open); menu.setAttribute('aria-expanded', String(open)); };
  const setTheme = (theme) => { document.documentElement.dataset.theme = theme; AV.store.set('theme', theme); };

  function route() {
    if (location.hash === '#main') return; // the skip link
    cleanup();
    active = null;
    cleanup = () => {};
    setMenu(false);
    const [page, id] = location.hash.replace(/^#\/?/, '').split('/');
    const algorithm = page === 'algo' ? AV.find(id) : null;
    main.innerHTML = '';
    const root = main.appendChild(document.createElement('div'));
    if (algorithm) {
      AV.remember('recent', algorithm.id, 5);
      const kind = { graph: 'graph', sorting: 'array', searching: 'array' }[algorithm.category] || 'problem';
      const view = AV.pages[kind](root, algorithm);
      active = view.player;
      cleanup = () => view.player.stop();
    } else if (page === 'dashboard') AV.pages.dashboard(root);
    else if (!page) cleanup = AV.pages.landing(root);
    else root.innerHTML = '<h1>Page not found</h1><p class="empty">Try the <a href="#/dashboard">dashboard</a>.</p>';

    AV.$$('a', nav).forEach((a) => {
      const target = a.hash.split('/')[2];
      const current = target ? algorithm?.category === AV.find(target).category : a.hash === location.hash;
      a.toggleAttribute('data-current', Boolean(current));
    });
    document.title = `${algorithm ? algorithm.name : page === 'dashboard' ? 'Dashboard' : 'See Algorithms'} — AlgoVision`;
    window.scrollTo(0, 0);
  }

  document.addEventListener('keydown', (e) => {
    if (e.key === 'Escape') setMenu(false);
    if (!active || e.ctrlKey || e.metaKey || e.altKey || e.target.closest('input, button, a, select, .scroll')) return;
    const action = { ' ': () => active.toggle(), ArrowLeft: () => active.step(-1), ArrowRight: () => active.step(1), r: () => active.reset() }[e.key];
    if (action) { e.preventDefault(); action(); }
  });
  menu.addEventListener('click', () => setMenu(!nav.classList.contains('open')));
  AV.$('#theme-btn').addEventListener('click', () => setTheme(document.documentElement.dataset.theme === 'dark' ? 'light' : 'dark'));
  setTheme(AV.store.get('theme', 'light') === 'dark' ? 'dark' : 'light');

  AV.engine.load().then(() => {
    AV.$('#loader').remove();
    window.addEventListener('hashchange', route);
    route();
  }).catch((error) => {
    console.error(error);
    AV.$('#loader').textContent = 'The C++ engine could not load. Use a current browser with WebAssembly, and check that wasm/algovision.js exists.';
  });
})();
