// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 HUCraft
// what each button of the setup does
for (const tab of all('[data-step]')) tab.addEventListener('click', () => go(tab.dataset.step));

$('accept').addEventListener('change', () => {
  if (!$('accept').checked) localStorage.removeItem('accepted');
  refresh();
});
$('start').addEventListener('click', () => {
  localStorage.setItem('accepted', 'yes');
  go('connect');
});

$('connect-form').addEventListener('submit', async event => {
  event.preventDefault();
  const input = { host: $('host').value.trim(), port: Number($('port').value), password: $('password').value };
  const result = await ask('connect', input, 'Connexion…');
  if (!result) return;
  view.connected = true;
  show(result.status);
  go('install');
  if (result.removal === 'removed') say('Désinstallation terminée.');
});

$('search').addEventListener('click', async () => {
  const found = await ask('search', null, 'Recherche du boîtier sur le câble…');
  if (found === null) say('Boîtier introuvable. Vérifiez le câble et le contact.', true);
  if (!found) return;
  $('host').value = found.host;
  $('port').value = found.port;
  say('Boîtier trouvé à ' + found.host + '.');
});

$('install').addEventListener('click', async () => {
  $('bar').hidden = false;
  $('bar').value = 0;
  const status = await ask('install', null, 'Installation…');
  $('bar').hidden = true;
  if (!status) return;
  show(status);
  go('restart');
  say('Installation terminée. Redémarrez maintenant le boîtier NBT.');
});

$('remove').addEventListener('click', async () => {
  if (!await confirmed('Désinstaller NBTmonitor ?', 'Les fichiers seront supprimés après le redémarrage du boîtier NBT.')) return;
  const result = await ask('remove', null, 'Désinstallation…');
  if (!result) return;
  show(result.status);
  refresh();
  if (result.outcome !== 'restart') return;
  go('restart');
  say('Désactivé. Redémarrez le boîtier NBT, puis reconnectez-vous pour supprimer les fichiers.');
});

$('restart').addEventListener('click', async () => {
  const text = "L'écran s'éteint un instant et l'installation se déconnecte.";
  if (!await confirmed('Redémarrer le boîtier NBT ?', text)) return;
  view.working = true;
  refresh();
  say('Envoi du redémarrage…');
  const answer = await api.restart();
  view.working = false;
  if (answer.error) { refresh(); say(answer.error, true); }
  else disconnected('Le boîtier NBT redémarre. Reconnectez-vous dès qu\'il est de nouveau disponible.');
});

$('logs').addEventListener('click', async () => {
  const files = await ask('logs', null, 'Lecture des journaux…');
  if (!files) return;
  say('Journaux enregistrés. ');
  const link = document.createElement('a');
  link.textContent = 'Afficher dans le dossier';
  link.addEventListener('click', () => api.showFolder(files[0]));
  $('message').append(link);
});

api.onProgress(step => {
  $('bar').value = 100 * step.done / step.total;
  say(step.text + '…');
});
api.onLost(() => disconnected('La connexion au boîtier NBT a été perdue.'));
api.build().then(answer => {
  if (answer.error) say(answer.error, true);
  else $('build').textContent = '· version ' + answer.value.version;
});

$('accept').checked = accepted();
view.step = accepted() ? 'connect' : 'safety';
refresh();
