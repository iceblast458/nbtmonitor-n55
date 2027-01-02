// SPDX-License-Identifier: GPL-3.0-only
// checks the thresholds, rounding, missing channels and scenarios of the Stage 2+ simulator
const assert = require("assert");
const model = require("../../docs/stage2-simulator.js");

function states(state, screen) {
  return model.evaluate(state)[screen].cards.map(card => card.state);
}

function card(state, screen, key) {
  return model.evaluate(state)[screen].cards.find(item => item.key === key);
}

const sain = model.scenario("sain");
assert.deepStrictEqual(states(sain, 0), ["good", "good", "good", "good", "good", "good"]);
assert.deepStrictEqual(states(sain, 1), ["good", "good", "neutral", "neutral", "good", "good"]);
assert.deepStrictEqual(states(sain, 2), ["good", "good", "good", "good", "good", "good"]);
assert.deepStrictEqual(states(sain, 3), ["neutral", "neutral", "neutral", "neutral", "neutral", "neutral"]);
assert.strictEqual(card(sain, 0, "boost").value, "1.45");
assert.strictEqual(card(sain, 0, "corr_max").value, "1.20");
assert.strictEqual(card(sain, 1, "low_fuel").value, "4.6");
assert.strictEqual(card(sain, 1, "lambda_target").value, "0.80");
assert.strictEqual(card(sain, 2, "voltage").value, "14.2");
assert.strictEqual(card(sain, 2, "oil_pressure").value, "3.50");
assert.strictEqual(card(sain, 3, "fuel_flow").value, "55.5");

const limite = model.scenario("limite");
assert.deepStrictEqual(states(limite, 0), ["warn", "warn", "warn", "warn", "warn", "warn"]);
assert.deepStrictEqual(states(limite, 1), ["warn", "warn", "neutral", "neutral", "warn", "warn"]);
assert.deepStrictEqual(states(limite, 2), ["warn", "warn", "warn", "warn", "warn", "warn"]);
assert.deepStrictEqual(states(limite, 3), ["neutral", "neutral", "neutral", "neutral", "neutral", "neutral"]);

const bad = model.scenario("hors-plage");
assert.deepStrictEqual(states(bad, 0), ["bad", "bad", "bad", "bad", "bad", "bad"]);
assert.deepStrictEqual(states(bad, 1), ["bad", "bad", "neutral", "neutral", "bad", "bad"]);
assert.deepStrictEqual(states(bad, 2), ["bad", "bad", "bad", "bad", "bad", "bad"]);

const idle = model.scenario("ralenti");
assert.deepStrictEqual(states(idle, 0), ["good", "good", "good", "good", "neutral", "good"]);
assert.deepStrictEqual(states(idle, 1), ["good", "good", "neutral", "neutral", "good", "good"]);
assert.strictEqual(card(idle, 0, "lambda").value, "1.00");

const pump = model.scenario("panne-bp");
assert.deepStrictEqual(states(pump, 0), ["good", "good", "good", "warn", "bad", "bad"]);
assert.deepStrictEqual(states(pump, 1), ["bad", "good", "neutral", "neutral", "bad", "bad"]);
assert.deepStrictEqual(states(pump, 2), ["good", "good", "good", "good", "good", "good"]);

const absent = model.scenario("absent");
assert.strictEqual(card(absent, 0, "boost").state, "neutral");
assert.strictEqual(card(absent, 0, "lambda").state, "neutral");
assert.strictEqual(card(absent, 0, "rail").state, "neutral");
assert.strictEqual(card(absent, 1, "low_fuel").value, "--");
assert.strictEqual(card(absent, 1, "lambda_target").value, "--");
assert.strictEqual(card(absent, 2, "voltage").value, "--");
assert.strictEqual(card(absent, 2, "oil_pressure").state, "neutral");
assert.strictEqual(card(absent, 3, "speed").value, "--");
assert.strictEqual(model.controlState(absent, "lambda_target"), "neutral");
assert.strictEqual(model.controlState(absent, "oil_target"), "neutral");

const edge = model.scenario("sain");
edge.lambda = 0.83;
edge.lambda_target = 0.8;
edge.boost = 0.5;
assert.strictEqual(card(edge, 0, "lambda").state, "good");
edge.boost = 0.49;
assert.strictEqual(card(edge, 0, "lambda").state, "neutral");
edge.low_fuel = 3.96;
assert.strictEqual(card(edge, 1, "low_fuel").value, "4.0");
assert.strictEqual(card(edge, 1, "low_fuel").state, "warn");
edge.rail_target = 0;
assert.strictEqual(card(edge, 0, "rail").state, "neutral");
assert.strictEqual(model.formatControl("lambda_correction", 4), "+4 %");
assert.strictEqual(model.formatControl("low_fuel", 3.96), "3.96 bar");
assert.strictEqual(model.evaluate(sain).length, 4);
assert.strictEqual(model.evaluate(sain)[3].cards.length, 6);
console.log("Stage 2+ simulator checks passed");
