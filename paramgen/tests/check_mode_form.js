/* Exercise the actual grid, HTML form and edit payload with the editor API state. */
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const state = JSON.parse(fs.readFileSync(0, "utf8"));
const context = vm.createContext({});
for (const name of ["grid.js", "editor.js"]) {
  const source = fs.readFileSync(path.join(__dirname, "../src/pl_gui/web", name), "utf8");
  vm.runInContext(source, context, {filename: name});
}
const grid = vm.runInContext("gridView", context);
const form = vm.runInContext("editorView", context);
grid.search = "Sensor"; // Expand the imported array as the search box does.
const modes = new Map(grid.rows(state.tree).map(row => [row.path, row.mode]));
assert.equal(modes.get("Airspeed"), "PARAM_MODE_USER");
assert.equal(modes.get("NewParameter"), "PARAM_MODE_NONE");
assert.equal(modes.get("Sensor23po[1]"), "PARAM_MODE_FACTORY");

form.node = state.tree.find(node => node.name === "Sensor23po");
form.state = state;
const html = form.tagsGroup(form.node, state);
assert.match(html, />PARAM_MODE_FACTORY<\/div>/);
assert.doesNotMatch(html, /data-tag="ParamMode"/);
const modeInput = {dataset: {tag: "ParamMode"}, type: "select-one", value: "PARAM_MODE_USER"};
form.element = {querySelectorAll: selector => selector === "[data-tag]" ? [modeInput] : []};
assert.ok(!("ParamMode" in form.collect().tags));

const table = {...state, project: {...state.project, format: "param_table"}, fixedTags: {}};
form.state = table;
const editable = form.tagsGroup(form.node, table);
assert.match(editable, /<select data-tag="ParamMode">/);
assert.match(editable, /value="PARAM_MODE_FACTORY" selected/);
assert.equal(form.collect().tags.ParamMode, "PARAM_MODE_USER");
