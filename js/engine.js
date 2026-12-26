'use strict';
// The only file that talks to WebAssembly.
AV.engine = {
  async load() {
    const module = await createAlgoVision();
    const str = 'string';
    const num = 'number';
    this.sortFn = module.cwrap('runSort', str, [str, str]);
    this.searchFn = module.cwrap('runSearch', str, [str, str, num]);
    this.problemFn = module.cwrap('runProblem', str, [str, str]);
    this.graphFn = module.cwrap('runGraph', str, [str, num, num, str, num, num]);
  },
  parse(json) {
    const result = JSON.parse(json);
    if (result.error) throw new Error(result.error);
    return result;
  },
  problem(id, fields) { return this.parse(this.problemFn(id, fields.join('\n'))); },
  sort(id, values) { return this.parse(this.sortFn(id, values.join(','))); },
  search(id, values, target) { return this.parse(this.searchFn(id, values.join(','), target)); },
  graph(id, g) { return this.parse(this.graphFn(id, g.rows, g.cols, g.cells.join(''), g.start, g.goal)); },
};
