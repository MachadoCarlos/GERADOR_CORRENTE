#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

//
// Screens
//

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // label_corrente_alvo
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_corrente_alvo = obj;
            lv_obj_set_pos(obj, 8, 15);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Corrente setada :");
        }
        {
            // label_valor_corrente_alvo
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_valor_corrente_alvo = obj;
            lv_obj_set_pos(obj, 180, 9);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "0000");
        }
        {
            // label_valor_corrente_ajustada_1
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_valor_corrente_ajustada_1 = obj;
            lv_obj_set_pos(obj, 268, 9);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "uA");
        }
        {
            // label_corrente_lida
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_corrente_lida = obj;
            lv_obj_set_pos(obj, 8, 58);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "Corrente lida :");
        }
        {
            // label_valor_corrente_lida
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_valor_corrente_lida = obj;
            lv_obj_set_pos(obj, 158, 52);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "0000.0");
        }
        {
            // label_valor_corrente_ajustada_3
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_valor_corrente_ajustada_3 = obj;
            lv_obj_set_pos(obj, 268, 52);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_30, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text_static(obj, "uA");
        }
        {
            // bnt_10ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_10ua = obj;
            lv_obj_set_pos(obj, 11, 119);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar10ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "10uA");
                }
            }
        }
        {
            // bnt_30ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_30ua = obj;
            lv_obj_set_pos(obj, 11, 161);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar30ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "30uA");
                }
            }
        }
        {
            // bnt_90ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_90ua = obj;
            lv_obj_set_pos(obj, 11, 200);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar90ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "90uA");
                }
            }
        }
        {
            // bnt_100ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_100ua = obj;
            lv_obj_set_pos(obj, 117, 119);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar100ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "100uA");
                }
            }
        }
        {
            // bnt_300ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_300ua = obj;
            lv_obj_set_pos(obj, 117, 161);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar300ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "300uA");
                }
            }
        }
        {
            // bnt_900ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_900ua = obj;
            lv_obj_set_pos(obj, 117, 200);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar900ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "900uA");
                }
            }
        }
        {
            // bnt_1100ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_1100ua = obj;
            lv_obj_set_pos(obj, 222, 120);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar1100ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "1100uA");
                }
            }
        }
        {
            // bnt_1300ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_1300ua = obj;
            lv_obj_set_pos(obj, 222, 161);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar1300ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "1300uA");
                }
            }
        }
        {
            // bnt_1900ua
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_1900ua = obj;
            lv_obj_set_pos(obj, 222, 200);
            lv_obj_set_size(obj, 80, 30);
            lv_obj_add_event_cb(obj, action_ajustar1900ua, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "1900uA");
                }
            }
        }
        {
            // bnt_editar_corrente
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.bnt_editar_corrente = obj;
            lv_obj_set_pos(obj, 11, 85);
            lv_obj_set_size(obj, 291, 30);
            lv_obj_add_event_cb(obj, action_editar_corrente, LV_EVENT_PRESSED, (void *)0);
            {
                lv_obj_t *parent_obj = obj;
                {
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "Editar corrente");
                }
            }
        }
    }
    
    tick_screen_main();
}

void tick_screen_main() {
}

void create_screen_teclado() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.teclado = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 240);
    {
        lv_obj_t *parent_obj = obj;
        {
            // texto_numero
            lv_obj_t *obj = lv_textarea_create(parent_obj);
            objects.texto_numero = obj;
            lv_obj_set_pos(obj, 68, 6);
            lv_obj_set_size(obj, 192, 37);
            lv_textarea_set_max_length(obj, 4);
            lv_textarea_set_one_line(obj, false);
            lv_textarea_set_password_mode(obj, false);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // teclado_numerico
            lv_obj_t *obj = lv_buttonmatrix_create(parent_obj);
            objects.teclado_numerico = obj;
            lv_obj_set_pos(obj, 10, 48);
            lv_obj_set_size(obj, 300, 178);
            static const char *map[16] = {
                "1",
                "2",
                "3",
                "\n",
                "4",
                "5",
                "6",
                "\n",
                "7",
                "8",
                "9",
                "\n",
                "LIMPAR",
                "0",
                "SALVAR",
                NULL,
            };
            lv_buttonmatrix_set_map(obj, map);
            lv_obj_add_event_cb(obj, action_ler_teclado, LV_EVENT_PRESSED, (void *)0);
        }
    }
    
    tick_screen_teclado();
}

void tick_screen_teclado() {
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
    tick_screen_teclado,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 2) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), false, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_main();
    create_screen_teclado();
}