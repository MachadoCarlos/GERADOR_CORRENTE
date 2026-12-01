#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void action_editar_corrente(lv_event_t * e);
extern void action_ler_teclado(lv_event_t * e);
extern void action_ajustar10ua(lv_event_t * e);
extern void action_ajustar100ua(lv_event_t * e);
extern void action_ajustar1100ua(lv_event_t * e);
extern void action_ajustar30ua(lv_event_t * e);
extern void action_ajustar300ua(lv_event_t * e);
extern void action_ajustar1300ua(lv_event_t * e);
extern void action_ajustar90ua(lv_event_t * e);
extern void action_ajustar900ua(lv_event_t * e);
extern void action_ajustar1900ua(lv_event_t * e);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/