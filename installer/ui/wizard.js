// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 HUCraft
// the four steps of the setup: which one is shown, which may be opened, and what it says
const api = window.nbtmonitor;
const $ = id => document.getElementById(id);
const all = selector => [...document.querySelectorAll(selector)];

const STEPS = ['safety', 'connect', 'install', 'restart'];
const STATES = {
  none: ['Non installé', '', "NBTmonitor n'est pas installé sur le boîtier NBT."],
  incomplete: ['Installation incomplète', 'bad', 'Une copie a été interrompue. Installez de nouveau.'],
  waiting: ['Installé', 'wait', 'Redémarrez le boîtier NBT pour le démarrer.'],
  trial: ['Vérification', 'wait', 'Au premier démarrage, laissez le contact allumé pendant 2 minutes.'],
  working: ['Opérationnel', 'good', 'Ouvrez MENU → Informations sur le véhicule → NBTmonitor.'],
  blocked: ['Arrêté', 'bad', "Le garde-fou de démarrage l'a arrêté. Installez de nouveau."],
  removing: ['Désinstallation', 'wait', 'Redémarrez le boîtier NBT, puis reconnectez-vous pour terminer.'],
};
const view = { step: 'safety', connected: false, installed: false, working: false };

const accepted = () => localStorage.getItem('accepted') === 'yes';
const allowed = step => step === 'safety' || (step === 'connect' ? accepted() : view.connected);

function say(text, bad = false) {
  $('message').textContent = text;
  $('message').className = bad ? 'bad' : '';
}

function refresh() {
  for (const page of all('[data-page]')) page.hidden = page.dataset.page !== view.step;
  for (const tab of all('[data-step]')) {
    const step = tab.dataset.step;
    tab.disabled = view.working || !allowed(step);
    tab.className = step === view.step ? 'current' : STEPS.indexOf(step) < STEPS.indexOf(view.step) ? 'done' : '';
  }
  for (const button of all('[data-needs]')) button.disabled = view.working || !view.connected;
  $('remove').disabled = view.working || !view.connected || !view.installed;
  $('connect').disabled = $('search').disabled = view.working;
  $('start').disabled = !$('accept').checked;
  $('link').textContent = view.connected ? 'Connecté' : 'Non connecté';
  $('link').className = 'pill' + (view.connected ? ' good' : '');
}

function go(step) {
  if (!allowed(step)) return;
  view.step = step;
  say('');
  refresh();
}

function show(status) {
  const [title, kind, detail] = STATES[status.state];
  view.installed = status.state !== 'none' && status.state !== 'removing';
  const older = view.installed && status.current === false;
  $('badge').textContent = older ? 'Mise à jour disponible' : title;
  $('badge').className = 'pill ' + (older ? 'wait' : kind);
  $('detail').textContent = older ? "Le boîtier NBT a une autre version que celle de cette installation." : detail;
  $('install').textContent = !view.installed ? 'Installer' : older ? 'Mettre à jour' : 'Réinstaller';
}

// every request shows its failure in the same place and keeps the buttons off while it runs
async function ask(name, input, doing) {
  view.working = true;
  refresh();
  say(doing);
  const answer = await api[name](input);
  view.working = false;
  refresh();
  if (answer.error) say(answer.error, true);
  else say('');
  return answer.error ? undefined : answer.value;
}

function confirmed(title, text) {
  $('ask-title').textContent = title;
  $('ask-text').textContent = text;
  $('ask').returnValue = 'no';
  $('ask').showModal();
  return new Promise(resolve => {
    $('ask').addEventListener('close', () => resolve($('ask').returnValue === 'yes'), { once: true });
  });
}

function disconnected(text) {
  view.connected = view.installed = false;
  go(accepted() ? 'connect' : 'safety');
  say(text);
}
