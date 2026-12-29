#pragma once
// Generated from web/layout.html and web/styles.css. Run python tools/embed_assets.py after edits.
#include <string>

inline const std::string LAYOUT_HTML = []{
    std::string s;
    s += R"~~(<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta name="color-scheme" content="light">
  <title>{{TITLE}} | PAF-IAST Lost &amp; Found</title>
  <link rel="stylesheet" href="/styles.css">
</head>
<body>
  <div class="app-shell">
    <aside class="sidebar">
      <a class="brand" href="/" aria-label="PAF-IAST Lost and Found home">
        <span class="brand-mark" aria-hidden="true">P</span>
        <span>PAF-IAST<br><strong>Lost &amp; Found</strong></span>
      </a>
      <p class="side-label">WORKSPACE</p>
      <nav aria-label="Main navigation">
        <a class="{{DASHBOARD_CLASS}}" href="/"><span aria-hidden="true">▦</span> Overview</a>
        <a class="{{NEW_CLASS}}" href="/new"><span aria-hidden="true">＋</span> New report</a>
      </nav>
      <div class="sidebar-note">
        <span class="note-symbol">⌁</span>
        <p>Every lead starts with a report.</p>
        <small>Review possible matches with the owner before returning an item.</small>
      </div>
      <div class="sidebar-foot">GROUP 12 · CAMPUS DESK</div>
    </aside>
    <div class="main-wrap">
      <header class="topbar">
        <span class="topbar-title">Lost &amp; found / {{TITLE}}</span>
        <span class="topbar-right"><span class="live-dot"></span> Local C++ server</span>
      </header>
      <main class="content">{{BODY}}</main>
      <footer class="footer">PAF-IAST Lost &amp; Found <span>Built for careful handoffs.</span></footer>
    </div>
  </div>
</body>
</html>
)~~";
    return s;
}();

inline const std::string STYLES_CSS = []{
    std::string s;
    s += R"~~(:root {
  --ink: #14263d;
  --ink-soft: #43546a;
  --navy: #162d46;
  --navy-deep: #102237;
  --paper: #f4f7f8;
  --white: #fff;
  --line: #dce4e8;
  --sky: #dcecf1;
  --blue: #2b6680;
  --gold: #e9b863;
  --mint: #d8e9e5;
  --red: #a34d48;
  --radius: 17px;
  --shadow: 0 16px 44px rgba(25, 49, 69, .055);
}

* { box-sizing: border-box; }
html { scroll-behavior: smooth; }
body { margin: 0; overflow-x: hidden; background: var(--paper); color: var(--ink); font: 15px/1.55 "Trebuchet MS", "Segoe UI", sans-serif; }
a { color: inherit; text-decoration: none; }
button, input, textarea, select { font: inherit; }
button { cursor: pointer; }
:focus-visible { outline: 3px solid #67a8c4; outline-offset: 3px; }
.sr-only { position: absolute; width: 1px; height: 1px; padding: 0; margin: -1px; overflow: hidden; clip: rect(0,0,0,0); white-space: nowrap; border: 0; }

.app-shell { display: grid; grid-template-columns: 238px minmax(0, 1fr); min-height: 100vh; }
.sidebar { position: sticky; top: 0; display: flex; flex-direction: column; height: 100vh; min-height: 650px; padding: 37px 22px 26px; background: var(--navy-deep); color: #e7f1f3; }
.brand { display: flex; align-items: center; gap: 12px; padding: 0 7px; font-size: 14px; line-height: 1.13; letter-spacing: -.02em; }
.brand strong { font-size: 18px; letter-spacing: -.05em; }
.brand-mark { display: grid; place-items: center; width: 43px; height: 43px; border: 1px solid rgba(255,255,255,.32); border-radius: 13px; color: var(--gold); font: 27px Georgia, serif; }
.side-label { margin: 67px 13px 13px; color: #7f9bac; font-size: 10px; font-weight: 700; letter-spacing: .16em; }
.sidebar nav { display: grid; gap: 7px; }
.nav-link { display: flex; align-items: center; gap: 15px; padding: 12px 14px; border-radius: 10px; color: #a9bfca; font-weight: 700; transition: background .2s, color .2s, transform .2s; }
.nav-link span { font: 22px Georgia, serif; width: 23px; text-align: center; }
.nav-link:hover { background: rgba(255,255,255,.08); color: white; transform: translateX(2px); }
.nav-link.current { background: #25445d; color: white; box-shadow: inset 3px 0 0 var(--gold); }
.sidebar-note { margin-top: auto; padding: 22px 18px 20px; background: #203c52; border: 1px solid #335269; border-radius: 15px; }
.note-symbol { font: 36px Georgia, serif; color: var(--gold); line-height: 1; }
.sidebar-note p { margin: 13px 0 7px; font: 19px/1.15 Georgia, serif; }
.sidebar-note small { color: #bbccd4; font-size: 12px; line-height: 1.5; }
.sidebar-foot { margin: 22px 7px 0; color: #7e9baa; font-size: 10px; font-weight: 700; letter-spacing: .12em; }
.main-wrap { display: flex; flex-direction: column; min-width: 0; }
.topbar { display: flex; justify-content: space-between; align-items: center; min-height: 72px; padding: 0 clamp(23px, 4vw, 58px); background: #fff; border-bottom: 1px solid var(--line); color: #6c7b8a; font-size: 12px; }
.topbar-title { font-weight: 700; color: #61758a; }
.topbar-right { display: flex; align-items: center; gap: 9px; }
.live-dot { width: 7px; height: 7px; border-radius: 50%; background: #49a382; box-shadow: 0 0 0 4px #e5f4ed; }
.content { width: min(100%, 1500px); margin: 0 auto; padding: 33px clamp(23px, 4vw, 58px) 65px; flex: 1; }
.footer { display: flex; justify-content: space-between; gap: 20px; padding: 20px clamp(23px, 4vw, 58px); border-top: 1px solid var(--line); color: #91a0aa; font-size: 11px; }

.hero { position: relative; display: grid; grid-template-columns: minmax(0, 1.13fr) minmax()~~";
    s += R"~~(300px, .87fr); overflow: hidden; min-height: 364px; padding: clamp(33px, 4vw, 54px); border-radius: 22px; background: var(--navy); color: #fff; box-shadow: var(--shadow); }
.hero:before { content: ""; position: absolute; inset: 0; background: radial-gradient(circle at 80% 50%, rgba(90,147,168,.23), transparent 42%), repeating-linear-gradient(135deg, transparent 0 64px, rgba(255,255,255,.015) 64px 65px); pointer-events: none; }
.hero > div { position: relative; z-index: 1; }
.eyebrow { display: flex; align-items: center; gap: 12px; margin: 0 0 17px; color: #acd4df; font-size: 10px; font-weight: 800; letter-spacing: .16em; }
.eyebrow span { width: 20px; height: 1px; background: #83adba; }
.eyebrow-dark { color: var(--blue); }
.hero h1, .page-head h1 { margin: 0; font: 400 clamp(38px, 4.3vw, 62px)/1.02 Georgia, "Times New Roman", serif; letter-spacing: -.055em; }
.hero h1 em { color: #f3cb85; font-style: normal; }
.hero-copy { max-width: 500px; margin: 20px 0 27px; color: #cbdae2; line-height: 1.7; }
.hero-actions { display: flex; flex-wrap: wrap; gap: 11px; }
.button { display: inline-flex; align-items: center; justify-content: center; gap: 22px; min-height: 42px; padding: 10px 18px; border: 1px solid transparent; border-radius: 9px; font-size: 12px; font-weight: 800; line-height: 1.2; transition: transform .2s, box-shadow .2s, background .2s; }
.button:hover { transform: translateY(-2px); box-shadow: 0 8px 18px rgba(7, 22, 34, .12); }
.button-light { background: #fff; color: var(--navy); }
.button-outline { border-color: #658194; background: transparent; color: #fff; }
.button-outline:hover { background: #28475f; }
.button-dark { background: var(--navy); color: #fff; }
.button-dark:hover { background: #254b65; }
.hero-art { min-height: 240px; }
.art-orbit { position: absolute; display: block; width: 326px; height: 326px; border: 1px solid rgba(180,218,225,.12); border-radius: 50%; right: 2%; top: -18px; }
.orbit-two { width: 234px; height: 234px; top: 28px; right: calc(2% + 46px); border-color: rgba(180,218,225,.19); }
.art-card { position: absolute; display: flex; flex-direction: column; width: 191px; min-height: 114px; padding: 16px; border-radius: 12px; box-shadow: 0 20px 35px rgba(0,0,0,.15); }
.art-card small { font: 700 9px Consolas, monospace; letter-spacing: .05em; }
.art-card strong { margin: 12px 0 2px; font: 18px Georgia, serif; }
.art-card span { font-size: 11px; }
.art-card-lost { top: 36px; right: 24%; transform: rotate(-8deg); background: #f2c987; color: #3b3a32; }
.art-card-found { right: 3%; bottom: 23px; transform: rotate(8deg); background: #e8f1f3; color: #264b60; }
.art-center { position: absolute; display: grid; place-items: center; top: 45%; right: 25%; width: 72px; height: 72px; border: 1px solid rgba(255,255,255,.55); border-radius: 50%; background: #335c70; color: #f5d497; font: 40px Georgia, serif; box-shadow: 0 0 0 10px rgba(255,255,255,.06); }

.metrics { display: grid; grid-template-columns: repeat(4, 1fr); gap: 15px; margin: 22px 0 36px; }
.metric { position: relative; display: flex; flex-direction: column; min-height: 126px; padding: 20px 23px; border: 1px solid var(--line); border-radius: 14px; background: var(--white); box-shadow: 0 6px 18px rgba(25,49,69,.025); }
.metric:after { content: ""; position: absolute; top: 21px; right: 20px; width: 8px; height: 8px; border: 2px solid #a3bac4; border-radius: 50%; }
.metric-label { color: #63788a; font-size: 11px; font-weight: 800; letter-spacing: .04em; }
.metri)~~";
    s += R"~~(c strong { margin-top: 8px; font: 33px/1 Georgia, serif; letter-spacing: -.04em; }
.metric-detail { margin-top: 6px; color: #a2afb9; font-size: 11px; }
.metric:nth-child(3):after { border-color: var(--gold); }
.metric:nth-child(4):after { border-color: #7db9a9; }

.ledger, .detail-panel, .form-panel, .side-panel { border: 1px solid var(--line); border-radius: var(--radius); background: var(--white); box-shadow: var(--shadow); }
.ledger { padding: 27px 29px 5px; }
.section-heading { display: flex; justify-content: space-between; align-items: center; gap: 20px; }
.section-heading .eyebrow { margin-bottom: 7px; }
.section-heading h2, .panel-heading h2, .side-panel h2 { margin: 0; font: 400 29px/1.18 Georgia, serif; letter-spacing: -.04em; }
.section-heading p:not(.eyebrow), .panel-heading p, .side-panel p { margin: 7px 0 0; color: #8795a2; font-size: 12px; }
.filters { display: flex; flex-wrap: wrap; gap: 10px; margin: 26px 0 18px; }
.search-field { display: flex; align-items: center; flex: 1 1 240px; min-width: 200px; padding: 0 13px; border: 1px solid var(--line); border-radius: 9px; background: #f9fbfb; }
.search-field span:not(.sr-only) { color: #8fa4ae; font: 24px Georgia, serif; }
.search-field input { width: 100%; min-height: 41px; padding: 7px 9px; border: 0; outline: 0; background: transparent; color: var(--ink); font-size: 12px; }
.search-field:focus-within, .select-wrap:focus-within { border-color: #5994af; box-shadow: 0 0 0 3px #dceff5; }
.select-wrap { display: block; border: 1px solid var(--line); border-radius: 9px; background: #f9fbfb; }
.select-wrap select { min-height: 41px; padding: 7px 31px 7px 12px; border: 0; outline: 0; background: transparent; color: var(--ink-soft); font-size: 12px; }
.filter-button { min-height: 42px; }
.table-meta { display: flex; justify-content: space-between; padding: 0 2px 12px; color: #95a4ad; font-size: 11px; }
.table-meta span:first-child { color: #415a70; font-weight: 800; }
.table-scroll { overflow-x: auto; }
table { width: 100%; border-collapse: collapse; text-align: left; }
th { padding: 12px 11px; border-top: 1px solid var(--line); border-bottom: 1px solid var(--line); color: #8495a0; font-size: 10px; font-weight: 800; letter-spacing: .09em; text-transform: uppercase; white-space: nowrap; }
td { padding: 16px 11px; border-bottom: 1px solid #edf1f2; color: #536478; font-size: 12px; vertical-align: middle; white-space: nowrap; }
tr:last-child td { border-bottom: none; }
tbody tr:hover { background: #f9fbfb; }
.id-link { color: var(--blue); font: 700 12px Consolas, monospace; }
.id-link:hover, .view-link:hover, .match-card h3 a:hover { text-decoration: underline; }
.type-chip { display: inline-block; min-width: 48px; padding: 4px 7px; border-radius: 5px; font-size: 10px; font-weight: 800; text-align: center; }
.type-lost { background: #fdf0d8; color: #846128; }
.type-found { background: #dfeff0; color: #366778; }
.item-title { display: block; color: var(--ink); font-size: 12px; }
.cell-sub { display: block; margin-top: 3px; color: #9ba9b2; font-size: 10px; }
.badge { display: inline-flex; align-items: center; gap: 7px; padding: 5px 9px; border-radius: 50px; background: #e7f4ed; color: #448166; font-size: 10px; font-weight: 800; white-space: nowrap; }
.badge-dot { width: 5px; height: 5px; border-radius: 50%; background: currentColor; }
.badge-pending { background: #fff1d9; color: #9e7435; }
.badge-returned { background: #e9eef4; color: #60748b; }
.view-link { color: #5f879b; font-size: 19)~~";
    s += R"~~(px; }
.empty-state { display: grid; justify-items: center; padding: 55px 20px 65px; border-top: 1px solid var(--line); text-align: center; }
.empty-icon { display: grid; place-items: center; width: 54px; height: 54px; border-radius: 16px; background: #e9f1f3; color: var(--blue); font: 32px Georgia, serif; }
.empty-state h3 { margin: 13px 0 0; font: 24px Georgia, serif; }
.empty-state p { margin: 4px 0 19px; color: #8795a2; font-size: 12px; }
.message { margin: 17px 0; padding: 13px 18px; border-radius: 9px; background: #e4f3ec; color: #31694f; font-size: 12px; font-weight: 700; }
.message-error { background: #fff1ef; color: var(--red); }

.page-head { padding: 14px 0 29px; }
.back-link { display: inline-block; margin-bottom: 29px; color: #657f8e; font-size: 12px; font-weight: 800; }
.back-link:hover { color: var(--blue); }
.page-head h1 { font-size: clamp(38px, 4vw, 55px); }
.page-head > p:last-child, .report-heading p:last-child { max-width: 610px; margin: 12px 0 0; color: #788b99; font-size: 13px; }
.period { color: #d49c50; }
.report-form { max-width: 1000px; }
.form-panel { padding: 30px 34px 35px; margin-bottom: 17px; }
.panel-heading { display: flex; align-items: flex-start; gap: 17px; padding-bottom: 27px; border-bottom: 1px solid var(--line); }
.step { display: grid; place-items: center; flex: 0 0 35px; height: 35px; border-radius: 9px; background: #e8f0f3; color: var(--blue); font: 700 12px Consolas, monospace; }
.panel-heading h2 { font-size: 25px; }
.type-choice { display: grid; grid-template-columns: 1fr 1fr; gap: 12px; margin: 24px 0 28px; padding: 0; border: 0; }
.type-choice label { cursor: pointer; }
.type-choice input { position: absolute; opacity: 0; }
.type-choice span { display: flex; flex-direction: column; min-height: 84px; padding: 16px 18px; border: 1px solid var(--line); border-radius: 10px; background: #f9fbfb; }
.type-choice strong { font-size: 13px; }
.type-choice small { margin-top: 3px; color: #91a1ac; font-size: 11px; }
.type-choice input:checked + span { border-color: #5d9caa; background: #e9f3f5; box-shadow: 0 0 0 2px #dbeef0; }
.type-choice input:focus-visible + span { outline: 3px solid #67a8c4; }
.form-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 21px 18px; }
.form-field { display: flex; flex-direction: column; gap: 7px; }
.form-field > span { color: #405466; font-size: 11px; font-weight: 800; }
.form-field b { color: var(--red); }
.form-field input, .form-field textarea, .form-field select { width: 100%; min-height: 42px; padding: 10px 12px; border: 1px solid #d5e0e5; border-radius: 8px; outline: none; background: #fff; color: var(--ink); font-size: 12px; }
.form-field textarea { resize: vertical; min-height: 108px; }
.form-field input:focus, .form-field textarea:focus, .form-field select:focus { border-color: #5994af; box-shadow: 0 0 0 3px #dceff5; }
.form-field small { color: #94a1ac; font-size: 10px; }
.form-field.wide { margin-top: 23px; }
.form-field.location-field { grid-column: 1 / -1; }
.form-actions { display: flex; justify-content: flex-end; align-items: center; gap: 26px; padding: 12px 0 30px; }
.text-link { color: #788b99; font-size: 12px; font-weight: 800; }
.text-link:hover { text-decoration: underline; }

.detail-head { padding-bottom: 26px; }
.report-heading { display: flex; justify-content: space-between; align-items: center; gap: 20px; }
.report-heading .badge { flex: 0 0 auto; }
.detail-layout { display: grid; grid-template-columns: minmax(0, 1fr) 282px; align-items: )~~";
    s += R"~~(start; gap: 18px; }
.detail-main, .detail-side { display: grid; gap: 18px; min-width: 0; }
.detail-panel { padding: 29px 31px; }
.section-heading.compact h2 { font-size: 25px; }
.info-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 11px; margin-top: 25px; }
.info-tile { display: flex; flex-direction: column; gap: 6px; min-height: 76px; padding: 14px 16px; border-radius: 9px; background: #f5f8f9; }
.info-tile span, .description-block span { color: #8fa0ac; font-size: 10px; font-weight: 800; letter-spacing: .08em; text-transform: uppercase; }
.info-tile strong { overflow-wrap: anywhere; font-size: 12px; }
.description-block { margin-top: 24px; padding-top: 21px; border-top: 1px solid var(--line); }
.description-block p { margin: 9px 0 0; color: #5f7180; font-size: 12px; white-space: pre-wrap; overflow-wrap: anywhere; }
.matches-panel .section-heading { margin-bottom: 20px; }
.empty-mini { padding: 25px; border: 1px dashed #b8cbd1; border-radius: 10px; background: #f8fbfb; color: #78909c; font-size: 12px; text-align: center; }
.match-card { margin-top: 12px; padding: 19px; border: 1px solid #dbe5e8; border-radius: 10px; }
.match-top { display: flex; justify-content: space-between; gap: 14px; }
.match-id { color: var(--blue); font: 700 10px Consolas, monospace; letter-spacing: .07em; }
.match-card h3 { margin: 6px 0 2px; font: 21px Georgia, serif; }
.match-card p { margin: 0; color: #91a0aa; font-size: 11px; }
.score { display: flex; align-items: baseline; flex-wrap: wrap; justify-content: flex-end; min-width: 100px; }
.score strong { font: 35px/1 Georgia, serif; color: #2f6980; }
.score small { margin-left: 2px; color: #9aabb3; font-size: 11px; }
.score span { width: 100%; color: #6390a0; font-size: 10px; font-weight: 800; text-align: right; }
.score-breakdown { display: grid; grid-template-columns: repeat(6, 1fr); gap: 5px; margin-top: 18px; padding-top: 13px; border-top: 1px solid #edf1f2; }
.score-breakdown span { display: flex; flex-direction: column; gap: 2px; }
.score-breakdown small { color: #94a3ae; font-size: 9px; }
.score-breakdown b { color: #334e63; font: 700 11px Consolas, monospace; }
.score-breakdown em { color: #a9b6bd; font-style: normal; font-weight: 400; }
.side-panel { padding: 23px; }
.side-panel h2 { font-size: 22px; }
.side-panel .eyebrow { margin-bottom: 6px; }
.side-panel p { line-height: 1.55; }
.side-panel form { margin-top: 20px; }
.side-panel .form-field { margin-bottom: 16px; }
.full { width: 100%; }
.contact-person { display: flex; align-items: center; gap: 11px; margin-top: 19px; }
.avatar { display: grid; place-items: center; flex: 0 0 35px; height: 35px; border-radius: 50%; background: #dcebf0; color: #3e6e83; font: 18px Georgia, serif; text-transform: uppercase; }
.contact-person strong, .contact-person small { display: block; overflow-wrap: anywhere; }
.contact-person strong { font-size: 12px; }
.contact-person small { margin-top: 2px; color: #8c9ca7; font-size: 10px; }
.delete-form { padding: 3px 12px; color: #9ba6ae; font-size: 11px; }
.delete-form p { margin: 0 0 4px; }
.delete-form a { color: var(--red); font-size: 11px; font-weight: 800; }
.delete-form a:hover { text-decoration: underline; }
.error-page { display: grid; justify-items: start; padding: 70px 0; }
.error-code { color: #9eb7c3; font: 50px Georgia, serif; }
.error-page h1 { margin: 7px 0; font: 45px Georgia, serif; }
.error-page p { margin: 0 0 24px; color: #798b97; }
.confirm-actions { display: flex; align-items: center; gap: )~~";
    s += R"~~(10px; }
.confirm-actions .button-light { border-color: var(--line); }
.button-danger { background: #aa514d; color: #fff; }
.button-danger:hover { background: #8d3d39; }

@media (max-width: 1120px) {
  .app-shell { grid-template-columns: 190px minmax(0, 1fr); }
  .sidebar { padding-inline: 14px; }
  .hero { grid-template-columns: minmax(0, 1fr) 210px; }
  .art-card { width: 145px; min-height: 98px; }
  .art-card strong { font-size: 15px; }
  .art-card-lost { right: 13%; }
  .art-center { right: 16%; }
  .detail-layout { grid-template-columns: minmax(0, 1fr) 250px; }
}
@media (max-width: 850px) {
  .app-shell { display: block; }
  .sidebar { position: static; display: flex; flex-direction: row; align-items: center; min-height: 0; height: auto; padding: 15px 20px; }
  .brand { padding: 0; }
  .side-label, .sidebar-note, .sidebar-foot { display: none; }
  .sidebar nav { display: flex; gap: 5px; margin-left: auto; }
  .nav-link { gap: 7px; padding: 8px 10px; font-size: 11px; }
  .nav-link span { font-size: 18px; width: auto; }
  .hero { grid-template-columns: 1fr; }
  .hero-art { display: none; }
  .metrics { grid-template-columns: repeat(2, 1fr); }
  .detail-layout { grid-template-columns: 1fr; }
  .detail-side { grid-template-columns: 1fr 1fr; }
  .delete-form { grid-column: 1 / -1; }
}
@media (max-width: 560px) {
  .sidebar { padding: 12px 16px; }
  .brand { gap: 8px; font-size: 11px; }
  .brand strong { font-size: 13px; }
  .brand-mark { width: 34px; height: 34px; font-size: 22px; }
  .nav-link { font-size: 0; }
  .nav-link span { font-size: 22px; }
  .topbar { min-height: 53px; }
  .topbar-title { overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
  .topbar-right { font-size: 0; }
  .content { padding-top: 18px; }
  .hero { min-height: 0; padding: 31px 25px; }
  .hero h1 { font-size: 38px; }
  .hero-copy { font-size: 12px; }
  .metrics { gap: 9px; margin: 14px 0 22px; }
  .metric { min-height: 106px; padding: 15px; }
  .metric strong { font-size: 27px; }
  .metric-detail { font-size: 10px; }
  .ledger { padding: 22px 17px 4px; }
  .section-heading { align-items: flex-start; }
  .section-heading .button { display: none; }
  .section-heading h2 { font-size: 25px; }
  .filters { gap: 8px; }
  .search-field { flex-basis: 100%; }
  .select-wrap { flex: 1; }
  .select-wrap select { width: 100%; }
  .filter-button { width: 100%; }
  .table-meta span:last-child { display: none; }
  .form-panel, .detail-panel { padding: 22px 19px; }
  .form-grid, .type-choice, .info-grid, .detail-side { grid-template-columns: 1fr; }
  .score-breakdown { grid-template-columns: repeat(3, 1fr); row-gap: 11px; }
  .report-heading { align-items: flex-start; flex-direction: column; }
  .footer span { display: none; }
}
@media (prefers-reduced-motion: reduce) {
  html { scroll-behavior: auto; }
  *, *:before, *:after { transition-duration: .01ms !important; animation-duration: .01ms !important; }
}
)~~";
    return s;
}();
