#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_TECLADO = 2,
    _SCREEN_ID_LAST = 2
};

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *teclado;
    lv_obj_t *label_corrente_alvo;
    lv_obj_t *label_valor_corrente_alvo;
    lv_obj_t *label_valor_corrente_ajustada_1;
    lv_obj_t *label_corrente_lida;
    lv_obj_t *label_valor_corrente_lida;
    lv_obj_t *label_valor_corrente_ajustada_3;
    lv_obj_t *bnt_10ua;
    lv_obj_t *bnt_30ua;
    lv_obj_t *bnt_90ua;
    lv_obj_t *bnt_100ua;
    lv_obj_t *bnt_300ua;
    lv_obj_t *bnt_900ua;
    lv_obj_t *bnt_1100ua;
    lv_obj_t *bnt_1300ua;
    lv_obj_t *bnt_1900ua;
    lv_obj_t *bnt_editar_corrente;
    lv_obj_t *texto_numero;
    lv_obj_t *teclado_numerico;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void create_screen_teclado();
void tick_screen_teclado();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/