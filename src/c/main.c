// ╔══════════════════════════════════════════════════════════════════════════╗
// ║  SECTOR  –  Pebble Watchface                                            ║
// ║  Sektor-Uhr: Stundenring mit riesengroßem Radius, Ursprung am Bildrand. ║
// ║  12-Stunden-Modus. Alle Plattformen.                                    ║
// ╚══════════════════════════════════════════════════════════════════════════╝
#include <pebble.h>

// ═══════════════════════════════════════════════════════════════════════════
// LAYOUT – plattformspezifisch
// ═══════════════════════════════════════════════════════════════════════════
// DEF_CLOCK_R  = Stundenring-Radius bei Standardeinstellung
//              = 2 × SCREEN_R + CLOCK_OVERHANG − DEF_EDGE_MARGIN
// Auf rechteckigen Displays nicht konstant (richtungsabhängig), daher dort
// kein #define – Richtwert steht als Kommentar.

#ifdef PBL_PLATFORM_CHALK
  // Chalk (Pebble Time Round) – 180 × 180, rund
  #define SCREEN_R          90
  #define CLOCK_OVERHANG     8    // px: Uhrmittelpunkt über Bildrand hinaus
  #define DEF_EDGE_MARGIN   36    // px: Stundenring-Abstand vom Bildrand
  #define DEF_CLOCK_R      152    // = 2*90 + 8 − 36
  #define MC_R              24    // px: Minutenkreis-Radius
  #define MC_OFF            34    // px: Minutenkreis-Offset vom Uhrmittelpunkt
  #define HAND_W             5    // px: Zeigerstärke
  #define TIP_R              4    // px: Zeigerend-Punkt Radius
  #define TICK_R             2    // px: Viertelstunden-Punkt Radius
  #define MC_RING_W          3    // px: Minutenring-Linienbreite
  #define WF_FONT_HOURS    FONT_KEY_LECO_36_BOLD_NUMBERS
  #define WF_FONT_MINUTES  FONT_KEY_LECO_26_BOLD_NUMBERS_AM_PM
  #define HRS_BOX_W         52
  #define HRS_BOX_H         44
  #define HRS_VOFF          (-4)  // px: vertikale Font-Korrektur (ggf. anpassen)
  #define MIN_BOX_H         30
  #define MIN_VOFF          (-3)
#else
  #ifdef PBL_ROUND
    // Gabbro (Pebble Round 2) – 260 × 260, rund
    #define CLOCK_OVERHANG    10
    #define WF_FONT_HOURS    FONT_KEY_LECO_42_NUMBERS
    #define WF_FONT_MINUTES  FONT_KEY_LECO_32_BOLD_NUMBERS
    #define SCREEN_R        130
    #define DEF_EDGE_MARGIN  50
    #define DEF_CLOCK_R     220    // = 2*130 + 10 − 50
    #define MC_R             34
    #define MC_OFF           49
    #define HAND_W            7
    #define TIP_R             6
    #define TICK_R            3
    #define MC_RING_W          4
    #define HRS_BOX_W        60
    #define HRS_BOX_H        50
    #define HRS_VOFF         (-5)
    #define MIN_BOX_H        36
    #define MIN_VOFF         (-4)
  #elif defined(PBL_PLATFORM_EMERY)
    #define CLOCK_OVERHANG   10
    #define WF_FONT_HOURS    FONT_KEY_LECO_42_NUMBERS
    #define WF_FONT_MINUTES  FONT_KEY_LECO_32_BOLD_NUMBERS
    #define DEF_CLOCK_R     126
    #define DEF_EDGE_MARGIN  50
    #define MC_R             22
    #define MC_OFF           34
    #define HAND_W            4
    #define TIP_R             3
    #define TICK_R            2
    #define MC_RING_W          3
    #define HRS_BOX_W        52
    #define HRS_BOX_H        44
    #define HRS_VOFF         (-4)
    #define MIN_BOX_H        30
    #define MIN_VOFF         (-3)
  #else
    // Rechteckig – Aplite/Basalt/Diorite (144×168), Emery (200×228)
    #define CLOCK_OVERHANG    10
    #define WF_FONT_HOURS    FONT_KEY_LECO_36_BOLD_NUMBERS
    #define WF_FONT_MINUTES  FONT_KEY_LECO_26_BOLD_NUMBERS_AM_PM
    #define DEF_CLOCK_R     126
    #define DEF_EDGE_MARGIN  36
    #define MC_R             22
    #define MC_OFF           34
    #define HAND_W            4
    #define TIP_R             3
    #define TICK_R            2
    #define MC_RING_W          3
    #define HRS_BOX_W        52
    #define HRS_BOX_H        44
    #define HRS_VOFF         (-4)
    #define MIN_BOX_H        30
    #define MIN_VOFF         (-3)
  #endif
#endif

// ═══════════════════════════════════════════════════════════════════════════
// ZEIGER-LÄNGE
// Prozent der Strecke Uhrmittelpunkt → Bildrand (= full_len zur Laufzeit).
//   100 % → Spitze am Bildrand → nur noch Strich durch den Stundenring
//   ~80 % → Spitze liegt ungefähr auf dem Stundenring (Standardwert)
//    50 % → deutlich kürzerer Zeiger
// ═══════════════════════════════════════════════════════════════════════════
#define DEF_HAND_PCT     80

// ═══════════════════════════════════════════════════════════════════════════
// FARBEN
// ═══════════════════════════════════════════════════════════════════════════
#ifdef PBL_COLOR
  #define DEF_COL_BG      GColorBlack
  #define DEF_COL_FG      GColorWhite
  #define DEF_COL_ACCENT  GColorRed
  #define DEF_COL_TICK    GColorDarkGray
  #define DEF_COL_TIP     GColorWhite
#else
  #define DEF_COL_BG      GColorBlack
  #define DEF_COL_FG      GColorWhite
  #define DEF_COL_ACCENT  GColorWhite
  #define DEF_COL_TICK    GColorWhite
  #define DEF_COL_TIP     GColorWhite
#endif

// ═══════════════════════════════════════════════════════════════════════════
// DEBUG-MODUS  – Zeile einkommentieren zum Aktivieren
// ═══════════════════════════════════════════════════════════════════════════
// #define DEBUG_MODE
#define DEBUG_STEP  30    // simulierte Minuten pro Echtzeit-Sekunde

// ═══════════════════════════════════════════════════════════════════════════
// PERSIST-KEYS  (fest – nach Veröffentlichung nicht mehr ändern)
// ═══════════════════════════════════════════════════════════════════════════
//#define PKEY_EDGE_MARGIN   1
#define PKEY_CLOCK_R       1   // war PKEY_EDGE_MARGIN
#define PKEY_INVERT        2
#define PKEY_COL_BG        3
#define PKEY_COL_FG        4
#define PKEY_COL_ACCENT    5
#define PKEY_COL_TICK      6
#define PKEY_HAND_PCT      7
#define PKEY_TIP_VISIBLE   8
#define PKEY_COL_TIP       9
#define PKEY_CIR_VISIBLE  10
#define PKEY_DAT_VISIBLE  11


// ═══════════════════════════════════════════════════════════════════════════
// ZUSTAND
// ═══════════════════════════════════════════════════════════════════════════
static Window  *s_window;
static Layer   *s_canvas;
static GFont    s_font_hrs;
static GFont    s_font_min;

static int      s_hour;
static int      s_minute;
static int      s_date;
static int      s_clock_r;        // war s_edge_margin
static int      s_hand_pct;       // Zeigerlänge in % (0–100)
static bool     s_tip_visible;    // Zeigerend-Punkt an/aus
static bool     s_circle_visible; // Minuten-/Datumskreis sichtbar
static bool     s_date_visible;   // Datum anstelle Minuten
static GColor   s_col_bg;
static GColor   s_col_fg;
static GColor   s_col_accent;
static GColor   s_col_tick;
static GColor   s_col_tip;

#ifdef DEBUG_MODE
static int s_dbg_min;
#endif

// ═══════════════════════════════════════════════════════════════════════════
// HILFSFUNKTIONEN
// ═══════════════════════════════════════════════════════════════════════════

static GPoint polar_from(GPoint o, int32_t a, int r) {
  return GPoint(
    o.x + r * sin_lookup(a) / TRIG_MAX_RATIO,
    o.y - r * cos_lookup(a) / TRIG_MAX_RATIO
  );
}

// Pixel-Abstand Bildschirmmittelpunkt → Bildrand in Richtung `a`.
static int edge_r_px(int32_t a, GRect b) {
#if defined(PBL_PLATFORM_CHALK) || defined(PBL_ROUND)
  (void)a; (void)b;
  return SCREEN_R;
#else
  int32_t s = abs(sin_lookup(a));
  int32_t c = abs(cos_lookup(a));
  int hw = b.size.w / 2;
  int hh = b.size.h / 2;
  if (s == 0) return hh;
  if (c == 0) return hw;
  int rs = hw * TRIG_MAX_RATIO / s;
  int rt = hh * TRIG_MAX_RATIO / c;
  return (rs < rt) ? rs : rt;
#endif
}

// ═══════════════════════════════════════════════════════════════════════════
// ZEICHNEN
// ═══════════════════════════════════════════════════════════════════════════
static void canvas_update_proc(Layer *layer, GContext *ctx) {
  GRect  bounds = layer_get_bounds(layer);
  GPoint centre = GPoint(bounds.size.w / 2, bounds.size.h / 2);

#ifdef DEBUG_MODE
  int h = s_dbg_min / 60;
  int m = s_dbg_min % 60;

#else
  int h = s_hour;
  int m = s_minute;
#endif

  int d = s_date;
  
  int32_t ma = TRIG_MAX_ANGLE * ((h % 12) * 60 + m) / 720;
  int32_t ca = (ma + TRIG_MAX_ANGLE / 2) % TRIG_MAX_ANGLE;

  // Abstände
  // NEU: rc ist die Führungsgröße; cc wird daraus abgeleitet.
  // Der Stundenring erscheint immer DEF_EDGE_MARGIN px vom Bildrand.
  int er       = edge_r_px(ca, bounds);
  int rc       = s_clock_r;
  int cc_dist  = rc - er + DEF_EDGE_MARGIN;
  if (cc_dist < 0) cc_dist = 0;
  int full_len = cc_dist + er;               // cc → Bildrand (für Zeigerlänge)
  int hand_len = full_len * s_hand_pct / 100;
  GPoint cc   = polar_from(centre, ca, cc_dist);
  GPoint tip  = polar_from(cc, ma, hand_len);
  
  // ── Hintergrund ──────────────────────────────────────────────────────────
  graphics_context_set_fill_color(ctx, s_col_bg);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

  // ── Viertelstunden-Punkte ─────────────────────────────────────────────────
  graphics_context_set_fill_color(ctx, s_col_tick);
  for (int t = 15; t < 720; t += 15) {
    if (t % 60 == 0) continue;
    int32_t ta = TRIG_MAX_ANGLE * t / 720;
    graphics_fill_circle(ctx, polar_from(cc, ta, rc), TICK_R);
  }

  // ── Stundenzahlen ─────────────────────────────────────────────────────────
  graphics_context_set_text_color(ctx, s_col_fg);
  char buf[3];
  for (int i = 0; i < 12; i++) {
    int32_t ha = TRIG_MAX_ANGLE * i / 12;
    GPoint  hp = polar_from(cc, ha, rc);
    snprintf(buf, sizeof(buf), "%d", i == 0 ? 12 : i);
    GRect tr = GRect(
      hp.x - HRS_BOX_W / 2,
      hp.y - HRS_BOX_H / 2 + HRS_VOFF,
      HRS_BOX_W, HRS_BOX_H
    );
    graphics_draw_text(ctx, buf, s_font_hrs, tr,
      GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
  }

  // ── Minutenzeiger ─────────────────────────────────────────────────────────
  graphics_context_set_stroke_color(ctx, s_col_accent);
  graphics_context_set_stroke_width(ctx, HAND_W);
  graphics_draw_line(ctx, cc, tip);

  // Zeigerend-Punkt (optional, eigene Farbe)
  if (s_tip_visible) {
    graphics_context_set_fill_color(ctx, s_col_tip);
    graphics_fill_circle(ctx, tip, TIP_R);
  }

  // ── Minutenkreis: hohler Ring + zentrierte Minutenzahl ────────────────────
  // mc_off dynamisch: Minutenkreis bleibt stets am sichtbaren Bildrand
  if (s_circle_visible) {
    int mc_off = cc_dist - er + MC_R + 2;
    if (mc_off < MC_R) mc_off = MC_R;   // Minimum: Kreis überlappt nicht mit cc
    GPoint mcp = polar_from(cc, ma, mc_off);  
    graphics_context_set_fill_color(ctx, s_col_bg);
    graphics_fill_circle(ctx, mcp, MC_R);
    graphics_context_set_stroke_color(ctx, s_col_accent);
    graphics_context_set_stroke_width(ctx, MC_RING_W);
    graphics_draw_circle(ctx, mcp, MC_R);
    if( s_date_visible) {
      snprintf(buf, sizeof(buf), "%02d", d);
    }
    else {
      snprintf(buf, sizeof(buf), "%02d", m);
    }  
    GRect mr = GRect(
      mcp.x - MC_R,
      mcp.y - MIN_BOX_H / 2 + MIN_VOFF,
      MC_R * 2, MIN_BOX_H
    );
    graphics_context_set_text_color(ctx, s_col_fg);
    graphics_draw_text(ctx, buf, s_font_min, mr,
      GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
  }  
}

// ═══════════════════════════════════════════════════════════════════════════
// TICK-HANDLER
// ═══════════════════════════════════════════════════════════════════════════
static void tick_handler(struct tm *tick_time, TimeUnits changed) {
#ifdef DEBUG_MODE
  (void)tick_time; (void)changed;
  s_dbg_min = (s_dbg_min + DEBUG_STEP) % 720;
#else
  s_hour   = tick_time->tm_hour;
  s_minute = tick_time->tm_min;
#endif
  s_date = tick_time->tm_mday;
  layer_mark_dirty(s_canvas);
}

// ═══════════════════════════════════════════════════════════════════════════
// INBOX (Clay-Einstellungen)
// ═══════════════════════════════════════════════════════════════════════════
static void inbox_received_handler(DictionaryIterator *iter, void *context) {
  Tuple *t;

  t = dict_find(iter, MESSAGE_KEY_CLOCK_R);
  if (t) {
    s_clock_r = (int)t->value->int32;
    persist_write_int(PKEY_CLOCK_R, s_clock_r);
  }
  t = dict_find(iter, MESSAGE_KEY_HAND_PCT);
  if (t) {
    s_hand_pct = (int)t->value->int32;
    persist_write_int(PKEY_HAND_PCT, s_hand_pct);
  }
  t = dict_find(iter, MESSAGE_KEY_TIP_VISIBLE);
  if (t) {
    s_tip_visible = (bool)t->value->int32;
    persist_write_int(PKEY_TIP_VISIBLE, (int)s_tip_visible);
  }
  t = dict_find(iter, MESSAGE_KEY_INVERT);
  if (t) {
    bool inv = (bool)t->value->int32;
    persist_write_int(PKEY_INVERT, (int)inv);
#ifndef PBL_COLOR
    s_col_bg = inv ? GColorWhite : DEF_COL_BG;
    s_col_fg = inv ? GColorBlack : DEF_COL_FG;
#endif
  }
#ifdef PBL_COLOR
  t = dict_find(iter, MESSAGE_KEY_COLOR_BG);
  if (t) { s_col_bg     = GColorFromHEX(t->value->int32 & 0x00FFFFFF); persist_write_int(PKEY_COL_BG,     t->value->int32); }
  t = dict_find(iter, MESSAGE_KEY_COLOR_FG);
  if (t) { s_col_fg     = GColorFromHEX(t->value->int32 & 0x00FFFFFF); persist_write_int(PKEY_COL_FG,     t->value->int32); }
  t = dict_find(iter, MESSAGE_KEY_COLOR_ACCENT);
  if (t) { s_col_accent = GColorFromHEX(t->value->int32 & 0x00FFFFFF); persist_write_int(PKEY_COL_ACCENT, t->value->int32); }
  t = dict_find(iter, MESSAGE_KEY_COLOR_TICK);
  if (t) { s_col_tick   = GColorFromHEX(t->value->int32 & 0x00FFFFFF); persist_write_int(PKEY_COL_TICK,   t->value->int32); }
  t = dict_find(iter, MESSAGE_KEY_COLOR_TIP);
  if (t) { s_col_tip    = GColorFromHEX(t->value->int32 & 0x00FFFFFF); persist_write_int(PKEY_COL_TIP,    t->value->int32); }
#endif

  t = dict_find(iter, MESSAGE_KEY_CIRCLE_VISIBLE);
  if (t) {
    s_circle_visible = (bool)t->value->int32;
    persist_write_int(PKEY_CIR_VISIBLE, (int)s_circle_visible);
  }
  t = dict_find(iter, MESSAGE_KEY_DATE_VISIBLE);
  if (t) {
    s_date_visible = (bool)t->value->int32;
    persist_write_int(PKEY_DAT_VISIBLE, (int)s_date_visible);
  }
 
  layer_mark_dirty(s_canvas);
}

// ═══════════════════════════════════════════════════════════════════════════
// EINSTELLUNGEN LADEN
// ═══════════════════════════════════════════════════════════════════════════
static void load_settings(void) {
  s_clock_r = persist_exists(PKEY_CLOCK_R)
    ? persist_read_int(PKEY_CLOCK_R) : DEF_CLOCK_R; 
  s_hand_pct = persist_exists(PKEY_HAND_PCT)
    ? persist_read_int(PKEY_HAND_PCT) : DEF_HAND_PCT;
  s_tip_visible = persist_exists(PKEY_TIP_VISIBLE)
    ? (bool)persist_read_int(PKEY_TIP_VISIBLE) : true;

  bool inv = persist_exists(PKEY_INVERT) && (bool)persist_read_int(PKEY_INVERT);

#ifdef PBL_COLOR
  (void)inv;
  s_col_bg     = persist_exists(PKEY_COL_BG)     ? GColorFromHEX(persist_read_int(PKEY_COL_BG)     & 0x00FFFFFF) : DEF_COL_BG;
  s_col_fg     = persist_exists(PKEY_COL_FG)     ? GColorFromHEX(persist_read_int(PKEY_COL_FG)     & 0x00FFFFFF) : DEF_COL_FG;
  s_col_accent = persist_exists(PKEY_COL_ACCENT) ? GColorFromHEX(persist_read_int(PKEY_COL_ACCENT) & 0x00FFFFFF) : DEF_COL_ACCENT;
  s_col_tick   = persist_exists(PKEY_COL_TICK)   ? GColorFromHEX(persist_read_int(PKEY_COL_TICK)   & 0x00FFFFFF) : DEF_COL_TICK;
  s_col_tip    = persist_exists(PKEY_COL_TIP)    ? GColorFromHEX(persist_read_int(PKEY_COL_TIP)    & 0x00FFFFFF) : DEF_COL_TIP;
#else
  s_col_bg     = inv ? GColorWhite : DEF_COL_BG;
  s_col_fg     = inv ? GColorBlack : DEF_COL_FG;
  s_col_accent = DEF_COL_ACCENT;
  s_col_tick   = DEF_COL_TICK;
  s_col_tip    = DEF_COL_TIP;
#endif
}

// ═══════════════════════════════════════════════════════════════════════════
// WINDOW
// ═══════════════════════════════════════════════════════════════════════════
static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  s_canvas = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas, canvas_update_proc);
  layer_add_child(root, s_canvas);
  s_font_hrs = fonts_get_system_font(WF_FONT_HOURS);
  s_font_min = fonts_get_system_font(WF_FONT_MINUTES);
}

static void window_unload(Window *window) {
  layer_destroy(s_canvas);
}

// ═══════════════════════════════════════════════════════════════════════════
// INIT / DEINIT / MAIN
// ═══════════════════════════════════════════════════════════════════════════
static void init(void) {
  load_settings();

  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  s_hour   = t->tm_hour;
  s_minute = t->tm_min;

#ifdef DEBUG_MODE
  s_dbg_min = (s_hour % 12) * 60 + s_minute;
#endif

  s_window = window_create();
  window_set_background_color(s_window, GColorBlack);
  window_set_window_handlers(s_window, (WindowHandlers){
    .load   = window_load,
    .unload = window_unload,
  });
  window_stack_push(s_window, true);

  app_message_register_inbox_received(inbox_received_handler);
  app_message_open(256, 64);

#ifdef DEBUG_MODE
  tick_timer_service_subscribe(SECOND_UNIT, tick_handler);
#else
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
#endif
}

static void deinit(void) {
  tick_timer_service_unsubscribe();
  window_destroy(s_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
  return 0;
}