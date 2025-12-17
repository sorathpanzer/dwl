/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const int follow                    = 1;  /* 1 means follow windows when sent to another tag */
static const unsigned int borderpx         = 1;  /* border pixel of windows */
static const float rootcolor[]             = COLOR(0x000000ff);
static const float bordercolor[]           = COLOR(0x222222ff);
static const float focuscolor[]            = COLOR(0xdf73ffff); // Velvet: #df73ffee Cyan:33ccffee
static const float urgentcolor[]           = COLOR(0xff0000ff);
/* This conforms to the xdg-protocol. Set the alpha to zero to restore the old behavior */
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f}; /* You can also use glsl colors */

/* tagging - TAGCOUNT must be no greater than 31 */
#define TAGCOUNT (6)

/* passthrough */
static int passthrough = 0;

/* logging */
static int log_level = WLR_ERROR;

 /* NOTE: ALWAYS keep a rule declared even if you don't use rules (e.g leave at least one example) */
static const Rule rules[] = {
/* app_id                title          tags mask switchtotag isfloating monitor scratchkey */
	{ "Chromium-browser",  NULL,          1,        1,          0,         -1,     0   }, /* Start on currently visible tags floating, not tiled */
	{ "foot",              NULL,          2,        1,          0,         -1,     0   }, /* Start on currently visible tags floating, not tiled */
	{ "imv",               NULL,          1 << 2,   1,          0,         -1,     0   },
	{ "mpv",               NULL,          1 << 3,   1,          0,         -1,     0   },
	{ NULL,                "Kdenlive",    1 << 4,   1,          0,         -1,     0   },
	{ NULL,                "qutebrowser", 1 << 4,   1,          0,         -1,     0   },
	{ NULL,                "LibreOffice", 1 << 4,   1,          0,         -1,     0   },
	{ "dev.zed.Zed",       NULL,          1 << 4,   1,          0,         -1,     0   },
	{ "qemu",              NULL,          1 << 4,   1,          0,         -1,     0   },
	{ "obsidian",          NULL,          1 << 4,   1,          0,         -1,     0   },
	{ "blender",           NULL,          1 << 4,   1,          0,         -1,     0   },
	{ NULL,                "Signal",      1 << 5,   1,          0,         -1,     0   },
	{ "whatsapp-electron", NULL,          1 << 5,   1,          0,         -1,     0   },
	{ NULL,                "HyprWall",    0,        0,          1,         -1,     0   },
	{ "scratchpad",        NULL,          0,        0,          1,         -1,     's' },
};

static const char *autospawnapps[TAGCOUNT] = {
    "chromium", // tag 1
    "foot", // tag 2
    // lost+found"alacritty", // tag 3
    //"thunderbird", // tag 4
    //NULL, // no app for tag 5
};

/* layout(s) */
static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },
	{ "[M]",      monocle },
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "||",       col },
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899
*/
/* NOTE: ALWAYS add a fallback rule, even if you are completely sure it won't be used */
static const MonitorRule monrules[] = {
	/* name       mfact  nmaster scale layout       rotate/reflect                x    y */
	/* example of a HiDPI laptop monitor:
	{ "eDP-1",    0.5f,  1,      2,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
	*/
	/* defaults */
	{ NULL,       0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
	/* can specify fields: rules, model, layout, variant, options */
	/* example:
	.options = "ctrl:nocaps",
	*/
	.layout = "pt",
	.options = NULL,
};

/* numlock and capslock */
static const int numlock = 1;
static const int capslock = 0;

static const int repeat_rate = 25;
static const int repeat_delay = 600;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 1;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
/* You can choose between:
LIBINPUT_CONFIG_SCROLL_NO_SCROLL
LIBINPUT_CONFIG_SCROLL_2FG
LIBINPUT_CONFIG_SCROLL_EDGE
LIBINPUT_CONFIG_SCROLL_ON_BUTTON_DOWN
*/
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;

/* You can choose between:
LIBINPUT_CONFIG_CLICK_METHOD_NONE
LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS
LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER
*/
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;

/* You can choose between:
LIBINPUT_CONFIG_SEND_EVENTS_ENABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED_ON_EXTERNAL_MOUSE
*/
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;

/* You can choose between:
LIBINPUT_CONFIG_ACCEL_PROFILE_FLAT
LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE
*/
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;

/* You can choose between:
LIBINPUT_CONFIG_TAP_MAP_LRM -- 1/2/3 finger tap maps to left/right/middle
LIBINPUT_CONFIG_TAP_MAP_LMR -- 1/2/3 finger tap maps to left/middle/right
*/
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

static const int cursor_timeout = 5;

/* If you want to use the windows key for MODKEY, use WLR_MODIFIER_LOGO */
#define MODKEY WLR_MODIFIER_LOGO

#define TAGKEYS(KEY,SKEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, SKEY,           tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,SKEY,toggletag, {.ui = 1 << TAG} }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static const char *termcmd[] = { "foot", NULL };
static const char *menucmd[] = { "wmenu-run", "-f", "12", "-N", "000000", "-S", "74438e",  NULL };

/* named scratchpads - First arg only serves to match against key in rules*/
// static const char *scratchpadcmd[] = { "s", "havoc", "-i", "scratchpad", NULL };
static const char *scratchpadcmd[] = { "s", "foot", "-a", "scratchpad", "--override=colors.alpha=1", "--override=colors.background=111111", NULL };

static const Key keys[] = {
	/* Note that Shift changes certain key codes: c -> C, 2 -> at, etc. */
	/* modifier                  key                 function        argument */
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Return,     spawn,          {.v = menucmd} },
	{ MODKEY,                    XKB_KEY_Return,     spawn,          {.v = termcmd} },
	{ MODKEY,        	 	         XKB_KEY_b,          spawn,          SHCMD("dwlb -toggle-visibility eDP-1") },
	{ MODKEY,                    XKB_KEY_Down,       focusstack,     {.i = +1} },
	{ MODKEY,                    XKB_KEY_Up,         focusstack,     {.i = -1} },
	{ MODKEY,                    XKB_KEY_Right,      focusstack,     {.i = +1} },
	{ MODKEY,                    XKB_KEY_Left,       focusstack,     {.i = -1} },
	{ MODKEY,                    XKB_KEY_i,          incnmaster,     {.i = +1} },
	{ MODKEY,                    XKB_KEY_d,          incnmaster,     {.i = -1} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_plus,       setmfact,       {.f = -0.05f} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_minus,      setmfact,       {.f = +0.05f} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Escape,     viewnextocctag, {.i = -1} },
	{ MODKEY,                    XKB_KEY_Escape,     viewnextocctag, {.i = +1} },
	{ MODKEY,                    XKB_KEY_z,          zoom,           {0} },
	{ MODKEY,                    XKB_KEY_backslash,  view,           {0} },
	{ MODKEY,                    XKB_KEY_q,          killclient,     {0} },
	{ MODKEY,                    XKB_KEY_t,          setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                    XKB_KEY_f,          setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                    XKB_KEY_o,          setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                    XKB_KEY_c,          setlayout,      {.v = &layouts[3]} },
	{ MODKEY,                    XKB_KEY_a,          setlayout,      {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_space,      togglefloating, {0} },
	{ MODKEY,                    XKB_KEY_e,          togglefullscreen, {0} },
	{ MODKEY,                    XKB_KEY_0,          view,           {.ui = ~0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_equal,      tag,            {.ui = ~0} },
	{ MODKEY,                    XKB_KEY_comma,      focusmon,       {.i = WLR_DIRECTION_LEFT} },
	// { MODKEY,                    XKB_KEY_period,     focusmon,       {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_less,       tagmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_CTRL,  XKB_KEY_greater,    tagmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY,                    XKB_KEY_less,       togglescratch,  {.v = scratchpadcmd } },
	{ MODKEY,                    XKB_KEY_h,          focusortogglescratch, {.v = scratchpadcmd } },
	{ MODKEY,                    XKB_KEY_k,          focusortogglematchingscratch, {.v = scratchpadcmd } },
	{ MODKEY,        	 	         XKB_KEY_plus,       spawn,          SHCMD("pactl set-sink-volume 0 +10%") },
	{ MODKEY,        	 	         XKB_KEY_minus,      spawn,          SHCMD("pactl set-sink-volume 0 -10%") },
	{ MODKEY,        	 	         XKB_KEY_m,          spawn,          SHCMD("pactl set-sink-mute 0 toggle") },
	{ MODKEY,        	 	         XKB_KEY_v,          spawn,          SHCMD("hyprtools stream") },
	{ MODKEY,        	 	         XKB_KEY_w,          spawn,          SHCMD("pgrep qutebrowser || qutebrowser") },
	{ MODKEY,        	 	         XKB_KEY_period,     spawn,          SHCMD("searcher") },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_BackSpace,  spawn,          SHCMD("reboot") },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Delete,     spawn,          SHCMD("poweroff") },
	{ MODKEY,        	 	         XKB_KEY_BackSpace,  spawn,          SHCMD("systemctl suspend") },
	{ MODKEY,        	 	         XKB_KEY_Delete,     spawn,          SHCMD("swaylock -f -c 000000 & systemctl suspend") },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_asterisk,   spawn,          SHCMD("light -A 10") },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_underscore, spawn,          SHCMD("light -U 10") },
	{ 0,        	 	             XKB_KEY_F3,         spawn,          SHCMD("hyprbg") },
	{ 0,                         XKB_KEY_Print,      spawn,          SHCMD("screenshot --now") },
	{ MODKEY,        	 	         XKB_KEY_Print,      spawn,          SHCMD("screenshot --area") },
	{ MODKEY,                    XKB_KEY_1,          viewtag_spawn,  {.ui = 1 << 0} },
  { MODKEY,                    XKB_KEY_2,          viewtag_spawn,  {.ui = 1 << 1} },
	TAGKEYS(          XKB_KEY_1, XKB_KEY_exclam,                     0),
	TAGKEYS(          XKB_KEY_2, XKB_KEY_quotedbl,                   1),
	TAGKEYS(          XKB_KEY_3, XKB_KEY_numbersign,                 2),
	TAGKEYS(          XKB_KEY_4, XKB_KEY_dollar,                     3),
	TAGKEYS(          XKB_KEY_5, XKB_KEY_percent,                    4),
	TAGKEYS(          XKB_KEY_6, XKB_KEY_ampersand,                  5),
	// TAGKEYS(          XKB_KEY_7, XKB_KEY_slash,                      6),
	// TAGKEYS(          XKB_KEY_8, XKB_KEY_parenleft,                  7),
	// TAGKEYS(          XKB_KEY_9, XKB_KEY_parenright,                 8),
	{ MODKEY,                    XKB_KEY_x,          togglepassthrough, {0} },
	// { MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Q,          spawn,          SHCMD("pkill -f 'swaybg|waybar|dwl'") },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Q,          quit,              {0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_R,          spawn,          SHCMD("echo '1' > ~/.cache/dwl.quit; pkill -f 'swaybg|waybar|dwl'") },
	// { MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_R,          quit,           {0} },

	/* Ctrl-Alt-Backspace and Ctrl-Alt-Fx used to be handled by X server */
	{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_Terminate_Server, quit, {0} },
	/* Ctrl-Alt-Fx is used to switch to another VT, if you don't know what a VT is
	 * do not remove them.
	 */
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_XF86Switch_VT_##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
};
