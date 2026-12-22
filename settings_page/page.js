// page.js: the settings page of the lamp. Plain JavaScript, nothing loaded from
// outside: the phone has no internet on the lamp's hotspot. build.py puts this
// file, page.css and the two tables into page.html.
//
// Index
//   1. Small helpers
//   2. Tables: time zones and cities
//   3. Search: folding names, ranking
//   4. Talking to the lamp
//   5. WiFi
//   6. Hours and weekends
//   7. Time zone
//   8. Sky
//   9. Save and close
//  10. Start
(function () {
'use strict';

// ---------- 1. Small helpers ----------
function $(id) { return document.getElementById(id); }
function show(el, on) { el.hidden = !on; }
function text(el, s) { el.textContent = s; }
function make(tag, cls, s) {
  var el = document.createElement(tag);
  if (cls) el.className = cls;
  if (s != null) el.textContent = s;
  return el;
}
var encoder = new TextEncoder();
function bytes(s) { return encoder.encode(s).length; }

// The limits the lamp checks (main/settings_core.cpp, main/place.cpp, settings_page.md).
var SSID_BYTES = 32, PASS_MIN = 8, PASS_MAX = 63;
var HOTSPOT = 'komorebi';
var FOUND_SHOWN = 6;       // results of a search

// ---------- 2. Tables: time zones and cities ----------
// Zones: one line per rule, "rule <tab> name,name,!name". "!": known, not offered.
// Cities: "name|country|latitude|longitude|zone|other name,other name", biggest first.
// The zone of a city is a number in base 36: its place in the list of all zone names.
var ZONE_RULE = {}, ZONE_ALL = [], ZONE_OFFERED = [], ZONE_SMALL = {};
"@ZONES@".split('\n').forEach(function (line) {
  if (!line) return;
  var part = line.split('\t');
  part[1].split(',').forEach(function (name) {
    var extra = name.charAt(0) === '!';
    if (extra) name = name.slice(1);
    ZONE_RULE[name] = part[0];
    ZONE_SMALL[name.toLowerCase()] = name;
    ZONE_ALL.push(name);
    if (!extra) ZONE_OFFERED.push(name);
  });
});
var CITIES = "@CITIES@".split('\n').filter(Boolean).map(function (line) {
  var p = line.split('|');
  return { name: p[0], cc: p[1], lat: p[2], lon: p[3], zone: p[4] ? ZONE_ALL[parseInt(p[4], 36)] : '', other: p[5] ? p[5].split(',') : [] };
});

// The zone under the name the table has it, or '' when the table does not know it.
function knownZone(name) {
  if (!name) return '';
  if (ZONE_RULE[name]) return name;
  return ZONE_SMALL[String(name).toLowerCase()] || '';
}
function zoneLabel(name) { return name.replace(/_/g, ' '); }

var regions = null;
try { regions = new Intl.DisplayNames(['en'], { type: 'region' }); } catch (e) { regions = null; }
function country(cc) {
  if (!cc) return '';
  try {
    var n = regions && regions.of(cc.toUpperCase());
    if (n) return n;
  } catch (e) { /* the code as it is */ }
  return cc;
}
function placeLabel(p) {
  var c = country(p.cc);
  return c ? p.name + ', ' + c : p.name;
}
function clockIn(zone) {
  try {
    return new Intl.DateTimeFormat(undefined, { hour: 'numeric', minute: '2-digit', timeZone: zone }).format(new Date());
  } catch (e) { return ''; }
}

// ---------- 3. Search: folding names, ranking ----------
// "München", "Munchen" and "Muenchen" all find Munich: a name is folded to
// small letters without accents, and once more with ae, oe, ue for the umlauts.
function fold(s) {
  s = s.toLowerCase().replace(/ß/g, 'ss').replace(/æ/g, 'ae').replace(/ø/g, 'o').replace(/ł/g, 'l').replace(/đ/g, 'd').replace(/ı/g, 'i');
  if (s.normalize) s = s.normalize('NFD').replace(/[\u0300-\u036f]/g, '');
  return s.replace(/['\u2019`]/g, '').replace(/[^a-z0-9]+/g, ' ').trim();
}
function keysOf(name) {
  var a = fold(name);
  var b = fold(name.toLowerCase().replace(/ä/g, 'ae').replace(/ö/g, 'oe').replace(/ü/g, 'ue'));
  return a === b ? [a] : [a, b];
}
// 0: the same, 1: starts with it, 2: a word starts with it, 3: has it inside. -1: no.
function rank(q, key) {
  if (key === q) return 0;
  if (key.lastIndexOf(q, 0) === 0) return 1;
  if (key.indexOf(' ' + q) >= 0) return 2;
  return q.length >= 3 && key.indexOf(q) >= 0 ? 3 : -1;
}

var cityKeys = null;       // per city: [{ key, via }], via: the other name that gave the key
function findCities(q, limit) {
  if (!cityKeys) {
    cityKeys = CITIES.map(function (c) {
      var list = keysOf(c.name).map(function (k) { return { key: k, via: '' }; });
      c.other.forEach(function (o) {
        keysOf(o).forEach(function (k) { list.push({ key: k, via: o.trim() }); });
      });
      return list;
    });
  }
  var hits = [];
  cityKeys.forEach(function (list, i) {
    var best = 9, via = '';
    list.forEach(function (k) {
      var r = rank(q, k.key);
      if (r >= 0 && r < best) { best = r; via = k.via; }
    });
    if (best < 9) hits.push({ r: best, i: i, city: CITIES[i], via: via });
  });
  hits.sort(function (a, b) { return a.r - b.r || a.i - b.i; });
  return hits.slice(0, limit);
}

// A zone is found by its own name (Berlin, Europe) or by a city in it (Stuttgart).
function findZones(q) {
  var hits = [], seen = {}, out = [];
  ZONE_OFFERED.forEach(function (z, i) {
    var r = rank(q, fold(z.slice(z.lastIndexOf('/') + 1)));
    if (r < 0) {
      r = rank(q, fold(z));
      if (r >= 0) r += 4;
    }
    if (r >= 0) hits.push({ r: r, i: i, zone: z, sub: '' });
  });
  findCities(q, 40).forEach(function (h) {
    if (h.city.zone) hits.push({ r: h.r + 0.5, i: h.i, zone: h.city.zone, sub: placeLabel(h.city) });
  });
  hits.sort(function (a, b) { return a.r - b.r || a.i - b.i; });
  hits.forEach(function (h) {
    if (!seen[h.zone] && out.length < FOUND_SHOWN) { seen[h.zone] = 1; out.push(h); }
  });
  return out;
}

// A search field with its short list. o: box, input, list, none, noneText,
// find(folded text) gives [{ main, sub, value }], pick(value).
function finder(o) {
  function draw() {
    var q = fold(o.input.value), hits = q ? o.find(q) : [];
    o.list.textContent = '';
    hits.forEach(function (h) {
      var li = make('li'), b = make('button');
      b.type = 'button';
      b.appendChild(make('span', '', h.main));
      if (h.sub) b.appendChild(make('span', 'sub', h.sub));
      b.addEventListener('click', function () { o.pick(h.value); });
      li.appendChild(b);
      o.list.appendChild(li);
    });
    text(o.none, o.noneText);
    show(o.none, !!q && !hits.length);
  }
  o.input.addEventListener('input', draw);
  o.input.addEventListener('keydown', function (e) {
    if (e.key !== 'Enter') return;
    e.preventDefault();
    var first = o.list.querySelector('button');
    if (first) first.click();
  });
  return {
    open: function (focus) {
      o.input.value = '';
      draw();
      show(o.box, true);
      if (focus) o.input.focus();
    },
    close: function () { show(o.box, false); },
    isOpen: function () { return !o.box.hidden; }
  };
}

// ---------- 4. Talking to the lamp ----------
function ask(method, path, body, ms) {
  var stop = new AbortController();
  var timer = setTimeout(function () { stop.abort(); }, ms);
  var o = { method: method, cache: 'no-store', signal: stop.signal };
  if (body != null) {
    o.body = body;
    o.headers = { 'Content-Type': 'application/x-www-form-urlencoded' };
  }
  return fetch(path, o).then(
    function (r) { clearTimeout(timer); return r; },
    function (e) { clearTimeout(timer); throw e; });
}
function askState(ms) {
  return ask('GET', '/state', null, ms).then(function (r) {
    if (!r.ok) throw new Error('state');
    return r.json();
  });
}

var state = null;          // what the lamp said in /state
var touched = false;       // something changed since the last /alive
var finished = false;      // saved or closed: the page is done
function touch() { touched = true; setStatus(true); }
// The dot at the top and the line at the bottom say the same. Either may be missing.
// word: another thing to say while the dot asks for a look (asking, no answer).
function setStatus(changed, word) {
  var dot = $('dot'), line = $('state'), s = word || (changed ? 'not saved' : 'as on the lamp');
  if (dot) {
    dot.classList.toggle('is-warn', changed);
    dot.setAttribute('aria-label', s);
  }
  if (line) text(line, s);
}
function alive() {
  if (finished || !state || document.visibilityState !== 'visible') return;
  var t = touched;
  touched = false;
  ask('POST', '/alive', 'touched=' + (t ? 1 : 0), 5000).catch(function () { if (t) touched = true; });
}

// Errors: one line under the field it is about.
var ERRORS = ['wifi-err', 'ssid-err', 'pass-err', 'hours-err', 'week-err', 'zone-err', 'sky-err', 'save-err'];
var MARKED = ['ssid', 'pass', 'start', 'off', 'zone-q', 'city-q'];
var firstWrong = null;
function clearErrors() {
  ERRORS.forEach(function (id) { show($(id), false); });
  MARKED.forEach(function (id) { $(id).removeAttribute('aria-invalid'); });
  firstWrong = null;
}
function wrong(errId, message, input) {
  var e = $(errId);
  text(e, message);
  show(e, true);
  if (input) input.setAttribute('aria-invalid', 'true');
  if (!firstWrong) firstWrong = input || e;
}
function unmark(errId, input) {
  show($(errId), false);
  if (input) input.removeAttribute('aria-invalid');
}
function goToFirstWrong() {
  if (!firstWrong) return;
  var page = firstWrong.closest('[data-page]');
  if (page) showTab(page.getAttribute('data-page'));      // it may be on the other page
  if (firstWrong.tagName === 'INPUT' && firstWrong.offsetParent) firstWrong.focus();
  firstWrong.scrollIntoView({ block: 'center' });
}

// Two pages, WiFi and Lamp. Save takes what is on both.
function showTab(name) {
  ['wifi', 'lamp'].forEach(function (n) {
    show($('page-' + n), n === name);
    $('tab-' + n).setAttribute('aria-selected', n === name ? 'true' : 'false');
  });
}

// ---------- 5. WiFi ----------
var nets = [];             // { ssid, open, weak }, strongest first, each name once
var savedWifi = '';        // the WiFi the lamp has, '' on a first setup
var pick = null;           // null: none chosen, a number: nets[pick], 'other': typed
var wifiTouched = false;
var scanning = false, scanStart = 0, scanAgain = true;

function takeNets(wifi) {
  var seen = {};
  savedWifi = wifi.saved || '';
  nets = (wifi.networks || []).filter(function (n) {
    return n && typeof n.ssid === 'string' && n.ssid !== '';
  }).sort(function (a, b) { return (b.rssi || -100) - (a.rssi || -100); }).filter(function (n) {
    if (seen['=' + n.ssid]) return false;
    seen['=' + n.ssid] = 1;
    return true;
  }).map(function (n) { return { ssid: n.ssid, open: !!n.open, weak: (n.rssi || -100) < -75 }; });
}
function netIndex(ssid) {
  for (var i = 0; i < nets.length; i++) if (nets[i].ssid === ssid) return i;
  return -1;
}
function chosen() {
  if (pick === null) return null;
  if (pick === 'other') return { ssid: $('ssid').value, open: false, other: true };
  return nets[pick];
}
// Choose a network by name: from the list, or typed when it is not in it.
function choose(ssid) {
  var i = netIndex(ssid);
  if (i >= 0) { pick = i; return; }
  pick = 'other';
  $('ssid').value = ssid;
}

// The networks as one dropdown, as in the lamp's first WiFi page.
function drawNets() {
  var sel = $('net'), notes = [];
  function add(value, label, on) {
    var o = make('option', '', label);
    o.value = value;
    o.selected = on;
    sel.appendChild(o);
  }
  sel.textContent = '';
  if (pick === null) add('', nets.length ? 'choose a network' : 'no wifi found nearby', true);
  nets.forEach(function (n, i) {
    var tags = [];
    if (n.ssid === savedWifi) tags.push('saved');
    if (n.open) tags.push('no password');
    if (n.weak) tags.push('weak signal');
    add(String(i), n.ssid + (tags.length ? ' (' + tags.join(', ') + ')' : ''), pick === i);
  });
  add('other', 'other network', pick === 'other');
  if (savedWifi && netIndex(savedWifi) < 0) notes.push('Last WiFi: ' + savedWifi + ', not found.');
  text($('wifi-note'), notes.join(' '));
  show($('wifi-note'), notes.length > 0);
  drawPass();
}
function drawPass() {
  var n = chosen(), hint = '';
  show($('ssid-box'), pick === 'other');
  show($('pass-box'), !!n && (n.other || !n.open));
  if (n && !n.other && n.ssid === savedWifi) hint = 'A password is saved. Leave this empty to keep it.';
  if (n && n.other) hint = 'Leave this empty if the network has no password.';
  $('pass').placeholder = n && !n.other && n.ssid === savedWifi ? 'saved' : '';
  text($('pass-hint'), hint);
  show($('pass-hint'), !!hint);
}

function scanNote(s) {
  text($('scan-note'), s);
  show($('scan-note'), !!s);
}
function scan() {
  if (scanning) return;
  scanning = true;
  scanStart = Date.now();
  show($('scan'), false);
  if (!scanAgain) {                // the lamp did not come back last time: only ask it again
    scanNote('Asking the lamp.');
    scanLook();
    return;
  }
  scanNote('Scanning.');
  var wait = function () { setTimeout(scanLook, 2500); };
  ask('POST', '/scan', '', 4000).then(wait, wait);
}
function scanLook() {
  askState(3000).then(function (s) {
    var was = chosen(), name = was ? was.ssid : '', hadNone = pick === null;
    takeNets(s.wifi || {});
    if (was) choose(name);
    if (hadNone && !wifiTouched && netIndex(savedWifi) >= 0) pick = netIndex(savedWifi);
    scanning = false;
    scanAgain = true;
    drawNets();
    scanNote(nets.length ? 'Found ' + nets.length + (nets.length === 1 ? ' network.' : ' networks.') : '');
    text($('scan'), 'scan again');
    show($('scan'), true);
  }, function () {
    if (Date.now() - scanStart < 45000) { setTimeout(scanLook, 1500); return; }
    scanning = false;
    scanAgain = false;
    scanNote('The lamp has not come back. Join the hotspot "' + HOTSPOT + '" again on this device, then try again.');
    text($('scan'), 'try again');
    show($('scan'), true);
  });
}

// What /save gets for the WiFi. Marks what is wrong and returns null then.
function wifiFields() {
  var n = chosen(), pass, size;
  if (!n) return [['wifi', 'keep']];
  pass = n.other || !n.open ? $('pass').value : '';
  if (n.other && !n.ssid) {
    wrong('ssid-err', 'Type the name of the WiFi, or choose one from the list.', $('ssid'));
    return null;
  }
  if (n.ssid === savedWifi && !pass) return [['wifi', 'keep']];
  if (bytes(n.ssid) > SSID_BYTES) {
    wrong('ssid-err', 'This name is too long for a WiFi name.', $('ssid'));
    return null;
  }
  size = bytes(pass);
  if (!size && !n.other && !n.open) {
    wrong('pass-err', 'Type the password for ' + n.ssid + ', or choose another network.', $('pass'));
    return null;
  }
  if (size && (size < PASS_MIN || size > PASS_MAX)) {
    wrong('pass-err', 'A WiFi password has ' + PASS_MIN + ' to ' + PASS_MAX + ' characters.', $('pass'));
    return null;
  }
  return [['wifi', 'set'], ['ssid', n.ssid], ['pass', pass]];
}

// ---------- 6. Hours and weekends ----------
function minutes(v) {
  var m = /^([01][0-9]|2[0-3]):([0-5][0-9])/.exec(v || '');
  return m ? +m[1] * 60 + +m[2] : -1;
}
function drawHours() {
  var a = minutes($('start').value), b = minutes($('off').value), s = '', len, h, m;
  if (a >= 0 && b >= 0) {
    if (a === b) s = 'On all day.';
    else {
      len = (b - a + 1440) % 1440;
      h = Math.floor(len / 60);
      m = len % 60;
      s = 'On for ' + (h ? h + (h === 1 ? ' hour' : ' hours') : '') + (h && m ? ' ' : '') + (m ? m + ' min' : '') + '.';
      if (b < a) s += ' Ends the next day.';
    }
  }
  text($('hours-note'), s);
}
function radio(name) {
  var on = document.querySelector('input[name="' + name + '"]:checked');
  return on ? on.value : '';
}
function setRadio(name, value) {
  var el = document.querySelector('input[name="' + name + '"][value="' + value + '"]');
  if (el) el.checked = true;
}

// ---------- 7. Time zone ----------
var zone = '';             // the chosen zone, by name
var zoneOfPhone = false;   // taken from the phone because the lamp has none
var phoneZone = '';
var zoneFinder;
function drawZone() {
  var open = zoneFinder.isOpen(), now = zone ? clockIn(zone) : '';
  text($('zone-name'), zone ? zoneLabel(zone) : 'none chosen yet');
  text($('zone-time'), (zoneOfPhone ? 'From this device. ' : '') + (now ? 'It is ' + now + ' there now.' : ''));
  show($('zone-time'), !!zone);
  text($('zone-phone'), 'use this device\'s time zone: ' + zoneLabel(phoneZone));
  show($('zone-phone'), !open && !!zone && !!phoneZone && ZONE_RULE[phoneZone] !== ZONE_RULE[zone]);
  show($('zone-change'), !open && !!zone);
  text($('zone-keep'), 'keep ' + zoneLabel(zone));
  show($('zone-keep'), !!zone);
}
function setZone(name) {
  zone = name;
  zoneOfPhone = false;
  zoneFinder.close();
  unmark('zone-err', $('zone-q'));
  touch();
  drawZone();
}

// ---------- 8. Sky ----------
var city = null;           // the city on the second line: { name, cc, lat, lon }, saved: the lamp's own
var cityFinder;
function drawSky() {
  var byCity = radio('sky') === 'city', open = cityFinder.isOpen();
  text($('city-name'), city ? placeLabel(city) : 'a city');
  show($('city-change'), byCity && !!city && !open);
  text($('city-keep'), city ? 'keep ' + placeLabel(city) : '');
  show($('city-keep'), !!city);
}
function skyChanged() {
  if (radio('sky') === 'city' && !city) cityFinder.open(true);
  else cityFinder.close();
  unmark('sky-err', $('city-q'));
  drawSky();
}
function setCity(c) {
  city = { name: c.name, cc: c.cc, lat: c.lat, lon: c.lon };
  cityFinder.close();
  unmark('sky-err', $('city-q'));
  touch();
  drawSky();
}
function skyFields() {
  if (radio('sky') !== 'city') return [['place', state.place ? 'auto' : 'keep']];
  if (!city) {
    wrong('sky-err', 'Choose a city, or automatic.', $('city-q'));
    return null;
  }
  if (city.saved) return [['place', 'keep']];
  return [['place', 'set'], ['name', city.name], ['cc', city.cc], ['lat', city.lat], ['lon', city.lon]];
}


// ---------- 9. Save and close ----------
var busy = false;
function done(title, body, more) {
  finished = true;
  setStatus(false);        // saved, or the changes are dropped
  show($('form'), false);
  show($('wait'), false);
  text($('done-title'), title);
  text($('done-text'), body);
  text($('done-more'), more || '');
  show($('done-more'), !!more);
  show($('done'), true);
  window.scrollTo(0, 0);
  $('done-title').focus();
}

// A field the lamp refused: where the line goes, and what it says.
var REFUSED = {
  wifi: ['wifi-err', '', 'Choose the WiFi again.'],
  ssid: ['ssid-err', 'ssid', 'The lamp cannot use this WiFi name.'],
  pass: ['pass-err', 'pass', 'The lamp cannot use this password. It needs ' + PASS_MIN + ' to ' + PASS_MAX + ' characters.'],
  keep_pass: ['pass-err', 'pass', 'Type the password for this WiFi.'],
  start: ['hours-err', 'start', 'Set the time the lamp comes on.'],
  off: ['hours-err', 'off', 'Set the time the lamp goes off.'],
  weekends: ['week-err', '', 'Choose what happens on weekends.'],
  zone: ['zone-err', '', 'Choose the time zone again.'],
  rule: ['zone-err', '', 'Choose the time zone again.'],
  place: ['sky-err', '', 'Choose the city again, or automatic.'],
  name: ['sky-err', '', 'Choose the city again, or automatic.'],
  cc: ['sky-err', '', 'Choose the city again, or automatic.'],
  lat: ['sky-err', '', 'Choose the city again, or automatic.'],
  lon: ['sky-err', '', 'Choose the city again, or automatic.']
};

function save() {
  if (busy || finished) return;
  clearErrors();
  var a = minutes($('start').value), b = minutes($('off').value), week = radio('week');
  var w = wifiFields();
  if (a < 0) wrong('hours-err', 'Set the time the lamp comes on.', $('start'));
  else if (b < 0) wrong('hours-err', 'Set the time the lamp goes off.', $('off'));
  if (!week) wrong('week-err', 'Choose what happens on weekends.');
  if (!zone || !ZONE_RULE[zone]) {
    if (!zoneFinder.isOpen()) zoneFinder.open(false);
    drawZone();
    wrong('zone-err', 'Choose a time zone.', $('zone-q'));
  }
  var sky = skyFields();
  if (firstWrong || !w || !sky) { goToFirstWrong(); return; }

  var fields = w.concat([
    ['start', $('start').value.slice(0, 5)], ['off', $('off').value.slice(0, 5)], ['weekends', week],
    ['zone', zone], ['rule', ZONE_RULE[zone]]
  ], sky, [['now', String(Math.floor(Date.now() / 1000))]]);   // this device's clock, for a lamp without WiFi
  var body = fields.map(function (f) { return encodeURIComponent(f[0]) + '=' + encodeURIComponent(f[1]); }).join('&');
  var newWifi = w[0][1] === 'set' ? w[1][1] : '';
  busy = true;
  $('save').disabled = true;
  text($('save'), 'saving');
  ask('POST', '/save', body, 10000).then(function (r) {
    if (r.ok) {
      done('saved', 'The lamp restarts now. You can close this page.',
        newWifi ? 'It joins ' + newWifi + ' next. If that does not work, the hotspot "' + HOTSPOT + '" opens again and says so.' : '');
      return;
    }
    return r.json().then(function (j) {
      var at = REFUSED[j && j.field];
      if (at) wrong(at[0], at[2], at[1] ? $(at[1]) : null);
      else wrong('save-err', 'The lamp did not take the settings. Try again.');
    }, function () {
      wrong('save-err', 'The lamp did not take the settings. Try again.');
    });
  }, function () {
    wrong('save-err', 'No answer from the lamp. Check that this device is still on the hotspot "' + HOTSPOT + '", then try again.');
  }).then(function () {
    busy = false;
    $('save').disabled = false;
    text($('save'), 'save');
    goToFirstWrong();
  });
}

function closePage() {
  if (busy || finished) return;
  busy = true;
  var end = function () {
    done('closed', 'Nothing was changed. You can close this page.', 'The lamp goes back to what it was doing.');
  };
  ask('POST', '/close', '', 5000).then(end, end);
}

// ---------- 10. Start ----------
function fill(s) {
  state = s;
  var wifi = s.wifi || {};
  takeNets(wifi);
  pick = netIndex(savedWifi) >= 0 ? netIndex(savedWifi) : null;
  if (wifi.failed) {
    text($('failed'), 'Could not join ' + wifi.failed + '. Check the password.');
    show($('failed'), true);
    choose(wifi.failed);
    wifiTouched = true;
  }
  drawNets();

  $('start').value = s.start || '';
  $('off').value = s.off || '';
  drawHours();
  setRadio('week', s.weekends === false ? '0' : '1');

  try { phoneZone = knownZone(Intl.DateTimeFormat().resolvedOptions().timeZone); } catch (e) { phoneZone = ''; }
  zone = knownZone(s.zone);
  if (!zone && phoneZone) { zone = phoneZone; zoneOfPhone = true; }
  if (!zone) zoneFinder.open(false);
  drawZone();
  // A time zone taken from this device, or a WiFi to type again: not on the lamp yet.
  setStatus(zoneOfPhone || !!wifi.failed);

  if (s.place && s.place.name) {
    city = { name: s.place.name, cc: s.place.cc || '', lat: s.place.lat, lon: s.place.lon, saved: true };
    setRadio('sky', 'city');
  } else {
    setRadio('sky', 'auto');
  }
  drawSky();

  // WiFi first when the lamp has none it can use. Else the lamp's own settings.
  showTab(!savedWifi || netIndex(savedWifi) < 0 || wifi.failed ? 'wifi' : 'lamp');
  show($('wait'), false);
  show($('form'), true);
}

function load() {
  text($('wait-text'), 'Asking the lamp for its settings.');
  setStatus(true, 'asking the lamp');
  show($('wait-again'), false);
  show($('wait'), true);
  askState(8000).then(fill, function () {
    text($('wait-text'), 'No answer from the lamp. Check that this device is on the hotspot "' + HOTSPOT + '".');
    setStatus(true, 'no answer');
    show($('wait-again'), true);
  });
}

zoneFinder = finder({
  box: $('zone-find'), input: $('zone-q'), list: $('zone-list'), none: $('zone-none'),
  noneText: 'No time zone found. Try a big city nearby.',
  find: function (q) {
    return findZones(q).map(function (h) { return { main: zoneLabel(h.zone), sub: h.sub || clockIn(h.zone), value: h.zone }; });
  },
  pick: setZone
});
cityFinder = finder({
  box: $('city-find'), input: $('city-q'), list: $('city-list'), none: $('city-none'),
  noneText: 'No city found. Try a bigger city nearby.',
  find: function (q) {
    return findCities(q, FOUND_SHOWN).map(function (h) { return { main: placeLabel(h.city), sub: h.via ? 'also ' + h.via : '', value: h.city }; });
  },
  pick: setCity
});

$('net').addEventListener('change', function () {
  var v = this.value;
  pick = v === '' ? null : v === 'other' ? 'other' : +v;
  wifiTouched = true;
  touch();
  unmark('wifi-err');
  unmark('ssid-err', $('ssid'));
  unmark('pass-err', $('pass'));
  $('pass').value = '';
  drawPass();
  if (pick === 'other') $('ssid').focus();
});
$('ssid').addEventListener('input', function () { wifiTouched = true; touch(); unmark('ssid-err', $('ssid')); });
$('pass').addEventListener('input', function () { wifiTouched = true; touch(); unmark('pass-err', $('pass')); });
$('pass-show').addEventListener('change', function () { $('pass').type = this.checked ? 'text' : 'password'; });
$('scan').addEventListener('click', function () { touched = true; scan(); });   // a sign of life, not a change

['start', 'off'].forEach(function (id) {
  $(id).addEventListener('input', function () { touch(); unmark('hours-err', $(id)); drawHours(); });
});
Array.prototype.forEach.call(document.querySelectorAll('input[name="week"]'), function (el) {
  el.addEventListener('change', function () { touch(); unmark('week-err'); });
});

$('zone-change').addEventListener('click', function () { zoneFinder.open(true); drawZone(); });
$('zone-keep').addEventListener('click', function () { zoneFinder.close(); unmark('zone-err', $('zone-q')); drawZone(); });
$('zone-phone').addEventListener('click', function () { setZone(phoneZone); });

Array.prototype.forEach.call(document.querySelectorAll('input[name="sky"]'), function (el) {
  el.addEventListener('change', function () { touch(); skyChanged(); });
});
$('city-change').addEventListener('click', function () { cityFinder.open(true); drawSky(); });
$('city-keep').addEventListener('click', function () { cityFinder.close(); unmark('sky-err', $('city-q')); drawSky(); });

$('tab-wifi').addEventListener('click', function () { showTab('wifi'); });
$('tab-lamp').addEventListener('click', function () { showTab('lamp'); });
$('form').addEventListener('submit', function (e) { e.preventDefault(); save(); });
$('close').addEventListener('click', closePage);
$('wait-again').addEventListener('click', load);

// The lamp's address in the status line. A name there would be some other page's: it stays "hotspot" then.
if ($('where') && /^[0-9.:]+$/.test(location.host)) text($('where'), location.host);

setInterval(alive, 10000);
document.addEventListener('visibilitychange', alive);
load();
})();
