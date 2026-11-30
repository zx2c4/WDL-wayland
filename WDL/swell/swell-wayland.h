/* Cockos SWELL (Simple/Small Win32 Emulation Layer for Linux/OSX)
   Copyright (C) 2006 and later, Cockos, Inc.

    This software is provided 'as-is', without any express or implied
    warranty.  In no event will the authors be held liable for any damages
    arising from the use of this software.

    Permission is granted to anyone to use this software for any purpose,
    including commercial applications, and to alter it and redistribute it
    freely, subject to the following restrictions:

    1. The origin of this software must not be misrepresented; you must not
       claim that you wrote the original software. If you use this software
       in a product, an acknowledgment in the product documentation would be
       appreciated but is not required.
    2. Altered source versions must be plainly marked as such, and must not be
       misrepresented as being the original software.
    3. This notice may not be removed or altered from any source distribution.


  */


#pragma once

#include "swell.h"
#include <stdint.h>

static const int SWELL_WAYLAND_SCALE_ONE = 120;
static const int SWELL_WAYLAND_MAX_INTEGER_SCALE = 16;

static inline int swell_wayland_pixels(int logical, int scale)
{
  const int64_t product = (int64_t)logical * scale;
  const int half = SWELL_WAYLAND_SCALE_ONE / 2;
  return (int)((product + (product < 0 ? -half : half)) / SWELL_WAYLAND_SCALE_ONE);
}

static inline int swell_wayland_output_scale(int physical, int logical, int integer_scale)
{
  if (physical > 0 && logical > 0)
  {
    const int64_t scale = ((int64_t)physical * SWELL_WAYLAND_SCALE_ONE + logical / 2) / logical;
    if (scale > 0 && scale <= SWELL_WAYLAND_MAX_INTEGER_SCALE * SWELL_WAYLAND_SCALE_ONE) return (int)scale;
  }
  return integer_scale * SWELL_WAYLAND_SCALE_ONE;
}

static const int max_window_size_pixels = 32768;

static inline int ceil_scale(int v, int s)
{
  const int64_t n = (int64_t)v * SWELL_WAYLAND_SCALE_ONE;
  return (int)(n / s + (n % s > 0));
}

static inline int floor_scale(int v, int s)
{
  const int64_t n = (int64_t)v * SWELL_WAYLAND_SCALE_ONE;
  return (int)(n / s - (n % s < 0));
}

static inline int min_logical_size(int pixels, int scale)
{
  if (pixels <= 0) return 0;
  const int64_t minimum = (int64_t)pixels * SWELL_WAYLAND_SCALE_ONE - SWELL_WAYLAND_SCALE_ONE / 2;
  return (int)((minimum + scale - 1) / scale);
}

struct wl_display;
struct wl_interface;
struct wl_proxy;
struct wl_subsurface;
struct wl_surface;
struct wl_region;
struct _cairo;
typedef struct _cairo cairo_t;

enum SWELL_WaylandSurfaceRole { SWELL_WAYLAND_TOPLEVEL, SWELL_WAYLAND_POPUP, SWELL_WAYLAND_SUBSURFACE, SWELL_WAYLAND_DRAG_ICON };
enum { SWELL_WAYLAND_MOUSE_ENTER = 0x2a1, SWELL_WAYLAND_MOUSE_LEAVE = 0x2a3 };
struct SWELL_WaylandView;
struct SWELL_WaylandViewCallbacks
{
  void (*draw)(void *, cairo_t *);
  bool (*mouse)(SWELL_WaylandView *, void *, UINT, int, int, int, unsigned);
  bool (*key)(SWELL_WaylandView *, void *, bool, uint32_t, uint32_t, unsigned);
  void (*close)(SWELL_WaylandView *, void *);
  void (*focus)(SWELL_WaylandView *, void *, bool);
  void (*resize)(SWELL_WaylandView *, void *, int, int);
};
SWELL_WaylandView *swell_wayland_view_create(HWND owner, SWELL_WaylandView *parent, const RECT *rect, SWELL_WaylandSurfaceRole role, const SWELL_WaylandViewCallbacks *callbacks, void *data);
void swell_wayland_view_destroy(SWELL_WaylandView *view);
void swell_wayland_view_cancel_input(SWELL_WaylandView *view);
bool swell_wayland_view_begin_move(SWELL_WaylandView *view);
void swell_wayland_view_move(SWELL_WaylandView *view, const RECT *rect);
void swell_wayland_view_show(SWELL_WaylandView *view, bool visible);
void swell_wayland_view_invalidate(SWELL_WaylandView *view, const RECT *rect = NULL);
void swell_wayland_view_focus(SWELL_WaylandView *view);
void swell_wayland_view_present(SWELL_WaylandView *view);
bool swell_wayland_view_has_pointer(SWELL_WaylandView *view, POINT *point = NULL);
bool swell_wayland_can_warp_pointer();
void swell_wayland_view_warp_pointer(SWELL_WaylandView *view, int x, int y);
void swell_wayland_view_set_cursor(SWELL_WaylandView *view, const char *name, const uint32_t *pixels, int width, int height, int hotspot_x, int hotspot_y);
void swell_wayland_view_return_key(SWELL_WaylandView *view, uint32_t code, unsigned state, bool down);
void swell_wayland_view_set_title(SWELL_WaylandView *view, const char *title);
void swell_wayland_view_fullscreen(SWELL_WaylandView *view);
void swell_wayland_view_set_decorated(SWELL_WaylandView *view, bool decorated);
void swell_wayland_view_set_size_limits(SWELL_WaylandView *view, int min_width, int min_height, int max_width, int max_height);
void swell_wayland_view_set_input(SWELL_WaylandView *view, bool enabled);
wl_region *swell_wayland_make_region(int scale, const RECT *rects, int count);
void swell_wayland_view_set_input_region(SWELL_WaylandView *view, const RECT *rects, int count);
void swell_wayland_view_rect(SWELL_WaylandView *view, RECT *rect);
const char *swell_wayland_view_output(SWELL_WaylandView *view, RECT *rect);
int swell_wayland_xwayland_buffer_scale();
wl_surface *swell_wayland_view_surface(SWELL_WaylandView *view, int *scale = NULL);
bool swell_wayland_first_uri_path(const char *data, size_t size, char *out, size_t capacity);
void swell_wayland_read_clipboard_text(void (*receive)(void *, const char *, size_t), void *data);

bool swell_load_wlserver();
wl_display *swell_wayland_client_open(wl_display *session);
bool swell_wayland_client_close(wl_display *client);
wl_proxy *swell_wayland_client_share(wl_display *client, wl_proxy *object, const wl_interface *type, HWND hwnd);
void swell_wayland_client_forget(wl_proxy *object);
HWND swell_wayland_client_window(wl_surface *surface);
void swell_wayland_client_pointer_enter(wl_surface *surface, uint32_t seat, uint32_t serial);
void swell_wayland_default_cursor(HWND hwnd);

struct wl_event_queue;
struct wl_shm;
struct wl_registry;
struct wl_seat;
struct xdg_wm_base;
struct pollfd;
struct xdg_surface;
struct xdg_toplevel;

struct PopupParent
{
  const char *app_id = NULL;
  xdg_toplevel *toplevel = NULL;
  xdg_surface *role = NULL;
  wl_surface *surface = NULL, *editor = NULL;
  int x = 0, y = 0, scale = SWELL_WAYLAND_SCALE_ONE;
  uint32_t seat = 0;
};

xdg_wm_base *swell_wayland_bind_shell(wl_registry *, uint32_t name, uint32_t version);
void *swell_wayland_queue_wrapper(void *proxy, wl_event_queue *);
void swell_wayland_release_seat(wl_seat *);
void swell_wayland_block_host_input(wl_display *, bool);
void swell_wayland_set_menu_input_parent(wl_display *, wl_surface *, bool);
bool swell_wayland_commit_blank(wl_shm *, wl_surface *, int width, int height, POINT &buffer_size);
int swell_wayland_poll(wl_display *, wl_event_queue *, pollfd *, unsigned, bool read, int timeout);
void swell_wayland_cancel_read();
wl_display *swell_wayland_display();
wl_display *swell_wayland_popup_parent(SWELL_WaylandView *, PopupParent &);

int swell_xwl_raw_start(wl_display *);
void swell_xwl_stop();
void swell_xwl_enter_editor(uint32_t window);
bool swell_xwl_editor_input(HWND hwnd, SWELL_WaylandView *view);
void swell_xwl_set_locked_editor(wl_surface *surface);
wl_surface *swell_xwl_editor_parent(wl_surface *);
wl_subsurface *swell_xwl_attach(uint32_t, wl_surface *, int, int, int, uint32_t editor = 0,
    int notify = -1, wl_surface *key_parent = NULL);
void swell_xwl_detach(wl_subsurface *&role);
xdg_wm_base *swell_xwl_menu_shell(wl_event_queue *);
uint32_t swell_wayland_input_serial();
void swell_wayland_consume_key_release(uint32_t code);
void swell_xwl_record_press(wl_surface *, uint32_t seat, uint32_t serial);
void swell_xwl_forget_press(wl_surface *);
wl_surface *swell_xwl_last_press(uint32_t seat, uint32_t *serial = NULL);
