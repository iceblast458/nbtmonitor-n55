// SPDX-License-Identifier: GPL-3.0-only
// the Stage 2+ values, limits and scenarios shared by the browser simulator and its checks
(function (root, factory) {
  "use strict";
  const api = factory();
  if (typeof module === "object" && module.exports) module.exports = api;
  else root.Stage2Simulator = api;
})(typeof globalThis !== "undefined" ? globalThis : this, function () {
  "use strict";
  const COLORS = {good: "#4cd27a", warn: "#ffb02e", bad: "#ff5a5f", neutral: "#ffffff"};
  const STATE_TEXT = {good: "OK", warn: "\u00c0 surveiller", bad: "Hors plage", neutral: "\u2014"};
  const CONTROLS = {
    intake_temp: {label: "Temp. admission", unit: "\u00b0C", min: -20, max: 100, step: 1, decimals: 0, source: "580F"},
    oil_temp: {label: "Temp. huile", unit: "\u00b0C", min: 0, max: 160, step: 1, decimals: 0, source: "4402"},
    corr_max: {label: "Correction max. cylindres", unit: "1/s\u00b2", min: 0, max: 8, step: 0.01,
               decimals: 2, source: "4A30\u20264A35"},
    boost: {label: "Pression turbo", unit: "bar", min: 0, max: 2.5, step: 0.01, decimals: 2, source: "4205 / 4201"},
    boost_target: {label: "Pression turbo cible", unit: "bar", min: 0, max: 2.5, step: 0.01,
                   decimals: 2, source: "4AB0 / 4201"},
    rail: {label: "Pression rail", unit: "bar", min: 200, max: 1400, step: 1, decimals: 0, source: "58EF"},
    rail_target: {label: "Pression rail cible", unit: "bar", min: 200, max: 1400, step: 1,
                  decimals: 0, source: "4AC4"},
    lambda: {label: "Lambda", unit: "", min: 0.6, max: 1.2, step: 0.01, decimals: 2, source: "5889"},
    lambda_target: {label: "Lambda cible", unit: "", min: 0.6, max: 1.2, step: 0.01,
                    decimals: 2, source: "5816"},
    low_fuel: {label: "Pression carb. basse", unit: "bar", min: 2.5, max: 6, step: 0.01,
               decimals: 2, source: "58F3"},
    fuel_temp: {label: "Temp. carburant", unit: "\u00b0C", min: -20, max: 100, step: 1, decimals: 0, source: "4AD5"},
    ignition: {label: "Avance allumage", unit: "\u00b0", min: -20, max: 40, step: 1, decimals: 0, source: "59FA"},
    lambda_correction: {label: "Correction lambda", unit: "%", min: -20, max: 20, step: 1,
                        decimals: 0, signed: true, source: "5806"},
    lambda_adaptation: {label: "Adaptation lambda", unit: "%", min: -20, max: 20, step: 1,
                        decimals: 0, signed: true, source: "5807"},
    gearbox_oil: {label: "Huile bo\u00eete", unit: "\u00b0C", min: -20, max: 150, step: 1, decimals: 0, source: "DA12"},
    coolant: {label: "Temp. eau", unit: "\u00b0C", min: -20, max: 140, step: 1, decimals: 0, source: "4300"},
    voltage: {label: "Tension batterie", unit: "V", min: 10, max: 16, step: 0.1, decimals: 1, source: "586A"},
    charge_temp: {label: "Temp. air de suralim.", unit: "\u00b0C", min: -20, max: 100, step: 1,
                  decimals: 0, source: "59D4"},
    battery_temp: {label: "Temp. batterie", unit: "\u00b0C", min: -20, max: 80, step: 1, decimals: 0, source: "5854"},
    oil_pressure: {label: "Pression huile", unit: "bar", min: 0, max: 8, step: 0.01, decimals: 2, source: "4436"},
    oil_target: {label: "Pression huile cible", unit: "bar", min: 0, max: 8, step: 0.01, decimals: 2, source: "5862"},
    speed: {label: "Vitesse", unit: "km/h", min: 0, max: 260, step: 1, decimals: 0, source: "4AB1"},
    outside_temp: {label: "Temp. ext.", unit: "\u00b0C", min: -30, max: 50, step: 1, decimals: 0, source: "5817"},
    rpm: {label: "R\u00e9gime moteur", unit: "tr/min", min: 400, max: 7500, step: 10, decimals: 0, source: "4807"},
    oil_level: {label: "Niveau huile", unit: "mm", min: 0, max: 100, step: 1, decimals: 0, source: "4409"},
    air_mass: {label: "D\u00e9bit d'air", unit: "kg/h", min: 0, max: 700, step: 1, decimals: 0, source: "5812"},
    fuel_flow: {label: "D\u00e9bit carb.", unit: "l/h", min: 0, max: 80, step: 0.1, decimals: 1, source: "4ABF"}
  };
  const DEFAULT = {
    intake_temp: 35, oil_temp: 100, corr_max: 1.2, boost: 1.45, boost_target: 1.45, rail: 950,
    rail_target: 950, lambda: 0.8, lambda_target: 0.8, low_fuel: 4.6, fuel_temp: 45, ignition: 14,
    lambda_correction: 3, lambda_adaptation: 3, gearbox_oil: 90, coolant: 95, voltage: 14.2,
    charge_temp: 45, battery_temp: 30, oil_pressure: 3.5, oil_target: 3.5, speed: 180,
    outside_temp: 20, rpm: 4500, oil_level: 45, air_mass: 420, fuel_flow: 55.5
  };
  const CARDS = [{label: "Synth\u00e8se", keys: ["intake_temp", "oil_temp", "corr_max", "boost", "lambda", "rail"]},
                 {label: "Carburant", keys: ["low_fuel", "fuel_temp", "lambda_target", "ignition",
                                             "lambda_correction", "lambda_adaptation"]},
                 {label: "Temp\u00e9ratures", keys: ["gearbox_oil", "coolant", "voltage", "charge_temp",
                                                     "battery_temp", "oil_pressure"]},
                 {label: "Contexte", keys: ["speed", "outside_temp", "rpm", "oil_level", "air_mass", "fuel_flow"]}];
  const SCREEN_META = [
    {title: "STAGE 2", subtitle: "Contr\u00f4le indicatif \u00b7 1/4", hint: "Appuyer : \u00e9cran suivant"},
    {title: "STAGE 2+", subtitle: "Carburant et allumage \u00b7 2/4", hint: "Appuyer : \u00e9cran suivant"},
    {title: "STAGE 2+", subtitle: "Temp\u00e9ratures et pression \u00b7 3/4", hint: "Appuyer : \u00e9cran suivant"},
    {title: "STAGE 2+", subtitle: "Contexte moteur \u00b7 4/4", hint: "Appuyer : retour au d\u00e9but"}
  ];
  const SCREEN_UNITS = [
    {intake_temp: "\u00b0C", oil_temp: "\u00b0C", corr_max: "1/s\u00b2", boost: "bar", lambda: "", rail: "bar"},
    {low_fuel: "bar", fuel_temp: "\u00b0C", lambda_target: "", ignition: "\u00b0",
     lambda_correction: "%", lambda_adaptation: "%"},
    {gearbox_oil: "\u00b0C", coolant: "\u00b0C", voltage: "V", charge_temp: "\u00b0C",
     battery_temp: "\u00b0C", oil_pressure: "bar"},
    {speed: "km/h", outside_temp: "\u00b0C", rpm: "tr/min", oil_level: "mm", air_mass: "kg/h", fuel_flow: "l/h"}
  ];
  const SCREEN_CONTROLS = [
    ["intake_temp", "oil_temp", "corr_max", "boost", "boost_target", "rail", "rail_target", "lambda", "lambda_target"],
    ["low_fuel", "fuel_temp", "lambda_target", "ignition", "lambda_correction", "lambda_adaptation"],
    ["gearbox_oil", "coolant", "voltage", "charge_temp", "battery_temp", "oil_pressure", "oil_target"],
    ["speed", "outside_temp", "rpm", "oil_level", "air_mass", "fuel_flow"]
  ];
  const SCENARIOS = [
    {id: "sain", label: "WOT sain", note: "Toutes les valeurs suivies sont dans les plages."},
    {id: "limite", label: "WOT limite", note: "Plusieurs valeurs passent en orange.", values: {
      boost: 1.65, boost_target: 1.85, rail: 900, rail_target: 930, lambda: 0.85, intake_temp: 58,
      oil_temp: 130, corr_max: 3, low_fuel: 3.6, fuel_temp: 60, lambda_correction: 7,
      lambda_adaptation: -8, gearbox_oil: 115, coolant: 112, voltage: 12.5, charge_temp: 63,
      battery_temp: 55, oil_pressure: 3.2, oil_target: 3.5}},
    {id: "hors-plage", label: "WOT hors plage", note: "Plusieurs valeurs d\u00e9passent les rep\u00e8res.", values: {
      boost: 2, boost_target: 1.6, rail: 800, rail_target: 950, lambda: 0.95, intake_temp: 75,
      oil_temp: 145, corr_max: 5, low_fuel: 3.2, fuel_temp: 78, lambda_correction: 12,
      lambda_adaptation: -12, gearbox_oil: 128, coolant: 122, voltage: 11.2, charge_temp: 75,
      battery_temp: 68, oil_pressure: 2.5, oil_target: 3.5}},
    {id: "panne-bp", label: "Pompe BP faible", note: "Pression basse et trims \u00e9lev\u00e9s.", values: {
      boost: 1.45, boost_target: 1.7, rail: 800, rail_target: 950, lambda: 0.93, low_fuel: 2.8,
      fuel_temp: 55, lambda_correction: 11, lambda_adaptation: 12}},
    {id: "ralenti", label: "Ralenti", note: "La lambda n'est pas jug\u00e9e sous 0,50 bar de suralimentation.", values: {
      intake_temp: 30, oil_temp: 95, corr_max: 0.5, boost: 0.02, boost_target: 0.02, rail: 350,
      rail_target: 350, lambda: 1, lambda_target: 1, low_fuel: 5, fuel_temp: 40, ignition: 8,
      lambda_correction: 1, lambda_adaptation: 2, gearbox_oil: 70, coolant: 90, voltage: 14.4,
      charge_temp: 30, battery_temp: 25, oil_pressure: 1.8, oil_target: 1.8, speed: 0, rpm: 850,
      oil_level: 42, air_mass: 14, fuel_flow: 1.2}},
    {id: "absent", label: "Capteurs absents", note: "Cibles et capteurs manquants : tirets et couleurs neutres.", values: {
      boost_target: null, rail_target: null, lambda_target: null, low_fuel: null, oil_target: null,
      voltage: null, speed: null}}
  ];

  function copy(source) { return Object.assign({}, source); }
  function number(state, key) {
    const value = state[key];
    return typeof value === "number" && Number.isFinite(value) ? value : null;
  }
  function cents(value) { return Math.round(value * 100); }
  function level(deviation, good, warn) {
    return deviation <= good ? "good" : deviation <= warn ? "warn" : "bad";
  }
  function band(value, goodLow, goodHigh, warnLow, warnHigh) {
    return value >= goodLow && value <= goodHigh ? "good" :
           value >= warnLow && value <= warnHigh ? "warn" : "bad";
  }
  function boostState(state) {
    const actual = number(state, "boost"), target = number(state, "boost_target");
    return actual === null || target === null ? "neutral" : level(Math.abs(cents(actual) - cents(target)), 10, 25);
  }
  function lambdaState(state) {
    const actual = number(state, "lambda"), target = number(state, "lambda_target");
    if (actual === null || target === null || target <= 0 || number(state, "boost") === null ||
        number(state, "boost") < 0.5) return "neutral";
    return level(Math.abs(cents(actual) - cents(target)), 3, 7);
  }
  function railState(state) {
    const actual = number(state, "rail"), target = number(state, "rail_target");
    return actual === null || target === null || target <= 0 ? "neutral" :
           level(Math.abs(Math.round(actual) - Math.round(target)), 15, 30);
  }
  function oilPressureState(state) {
    const actual = number(state, "oil_pressure"), target = number(state, "oil_target");
    return actual === null || target === null || target <= 0 ? "neutral" :
           level(Math.abs(cents(actual) - cents(target)), 25, 50);
  }
  function valueState(state, key) {
    const value = number(state, key);
    if (value === null) return "neutral";
    switch (key) {
      case "intake_temp": return value <= 50 ? "good" : value <= 65 ? "warn" : "bad";
      case "oil_temp": return band(value, 80, 125, 60, 140);
      case "corr_max": return level(Math.abs(cents(value)), 250, 400);
      case "boost": return boostState(state);
      case "lambda": return lambdaState(state);
      case "rail": return railState(state);
      case "low_fuel": return cents(value) >= 400 ? "good" : cents(value) >= 350 ? "warn" : "bad";
      case "fuel_temp": return value <= 55 ? "good" : value <= 70 ? "warn" : "bad";
      case "lambda_correction":
      case "lambda_adaptation": return level(Math.abs(Math.round(value)), 5, 10);
      case "gearbox_oil": return value > 120 ? "bad" : value >= 40 && value <= 110 ? "good" : "warn";
      case "coolant": return value > 117 ? "bad" : value >= 75 && value <= 110 ? "good" : "warn";
      case "voltage": return band(Math.round(value * 10), 130, 148, 120, 155);
      case "charge_temp": return value <= 60 ? "good" : value <= 65 ? "warn" : "bad";
      case "battery_temp": return value >= 0 && value <= 50 ? "good" : value >= -10 && value <= 60 ? "warn" : "bad";
      case "oil_pressure": return oilPressureState(state);
      default: return "neutral";
    }
  }
  function controlState(state, key) {
    if (["boost_target", "rail_target", "lambda_target", "oil_target", "ignition"].includes(key)) return "neutral";
    return valueState(state, key);
  }
  function formatCard(key, value) {
    if (value === null) return "--";
    switch (key) {
      case "boost": case "lambda": case "lambda_target": case "corr_max": case "oil_pressure":
        return value.toFixed(2);
      case "low_fuel": return (Math.round(value * 10) / 10).toFixed(1);
      case "voltage": case "fuel_flow": return value.toFixed(1);
      case "rail": return Math.round(value).toString();
      case "lambda_correction": case "lambda_adaptation": return Math.round(value).toString();
      default: return Math.round(value).toString();
    }
  }
  function formatControl(key, value) {
    if (value === null) return "absent";
    const control = CONTROLS[key];
    const sign = control.signed && value > 0 ? "+" : "";
    return sign + value.toFixed(control.decimals) + (control.unit ? " " + control.unit : "");
  }
  function scenario(id) {
    const found = SCENARIOS.find(item => item.id === id) || SCENARIOS[0];
    return Object.assign(copy(DEFAULT), found.values || {});
  }
  function evaluate(state) {
    return SCREEN_META.map((meta, index) => ({
      ...meta,
      cards: CARDS[index].keys.map(key => {
        const value = number(state, key);
        return {key, label: CONTROLS[key].label, unit: SCREEN_UNITS[index][key], source: CONTROLS[key].source,
                value: formatCard(key, value), state: value === null ? "neutral" : valueState(state, key)};
      })
    }));
  }
  return {COLORS, STATE_TEXT, CONTROLS, DEFAULT, SCENARIOS, CARDS, SCREEN_CONTROLS, evaluate, controlState,
          formatControl, formatCard, scenario, valueState};
});
