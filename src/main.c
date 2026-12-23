#include <libdragon.h>
#include <stdbool.h>
#include <stdint.h>

/*
 * GTA PARIS 64 — prototype de déplacement
 * Prototype 2D top-down destiné à valider l'entrée manette et le rendu
 * libdragon avant d'ajouter la vraie géométrie 3D.
 */

#define SCREEN_W 320
#define SCREEN_H 240

typedef struct {
    int x;
    int y;
    int speed;
} player_t;

static void rect(int x0, int y0, int x1, int y1, color_t color) {
    rdpq_set_mode_fill(color);
    rdpq_fill_rectangle(x0, y0, x1, y1);
}

static void draw_city(const player_t *p) {
    /* Fond et rues : palette rétro N64 */
    rect(0, 0, SCREEN_W, SCREEN_H, RGBA32(48, 91, 62, 255));

    /* Grille de rues parisiennes stylisée */
    rect(0, 94, SCREEN_W, 148, RGBA32(66, 66, 70, 255));
    rect(122, 0, 174, SCREEN_H, RGBA32(66, 66, 70, 255));
    rect(0, 116, SCREEN_W, 119, RGBA32(190, 174, 126, 255));
    rect(147, 0, 150, SCREEN_H, RGBA32(190, 174, 126, 255));

    /* Trottoirs */
    rect(0, 89, SCREEN_W, 94, RGBA32(145, 137, 119, 255));
    rect(0, 148, SCREEN_W, 153, RGBA32(145, 137, 119, 255));
    rect(117, 0, 122, SCREEN_H, RGBA32(145, 137, 119, 255));
    rect(174, 0, 179, SCREEN_H, RGBA32(145, 137, 119, 255));

    /* Immeubles : blocs bas-poly simplifiés */
    rect(12, 14, 103, 76, RGBA32(190, 157, 112, 255));
    rect(18, 20, 97, 70, RGBA32(211, 183, 142, 255));
    rect(194, 14, 304, 76, RGBA32(166, 135, 105, 255));
    rect(200, 20, 298, 70, RGBA32(204, 174, 137, 255));
    rect(12, 171, 103, 225, RGBA32(166, 135, 105, 255));
    rect(18, 177, 97, 219, RGBA32(204, 174, 137, 255));
    rect(194, 171, 304, 225, RGBA32(190, 157, 112, 255));
    rect(200, 177, 298, 219, RGBA32(211, 183, 142, 255));

    /* Fenêtres */
    for (int x = 26; x < 94; x += 18) {
        for (int y = 27; y < 66; y += 18)
            rect(x, y, x + 7, y + 9, RGBA32(66, 103, 126, 255));
        for (int y = 184; y < 216; y += 18)
            rect(x, y, x + 7, y + 9, RGBA32(66, 103, 126, 255));
    }
    for (int x = 208; x < 294; x += 18) {
        for (int y = 27; y < 66; y += 18)
            rect(x, y, x + 7, y + 9, RGBA32(66, 103, 126, 255));
        for (int y = 184; y < 216; y += 18)
            rect(x, y, x + 7, y + 9, RGBA32(66, 103, 126, 255));
    }

    /* Petites voitures de circulation */
    rect(42, 103, 62, 113, RGBA32(205, 45, 42, 255));
    rect(235, 129, 256, 140, RGBA32(48, 92, 176, 255));

    /* Voiture du joueur */
    rect(p->x - 9, p->y - 13, p->x + 9, p->y + 13, RGBA32(30, 103, 190, 255));
    rect(p->x - 6, p->y - 9, p->x + 6, p->y - 2, RGBA32(95, 164, 190, 255));
    rect(p->x - 6, p->y + 4, p->x + 6, p->y + 9, RGBA32(95, 164, 190, 255));
    rect(p->x - 11, p->y - 9, p->x - 8, p->y - 4, RGBA32(20, 20, 20, 255));
    rect(p->x + 8, p->y - 9, p->x + 11, p->y - 4, RGBA32(20, 20, 20, 255));
    rect(p->x - 11, p->y + 5, p->x - 8, p->y + 10, RGBA32(20, 20, 20, 255));
    rect(p->x + 8, p->y + 5, p->x + 11, p->y + 10, RGBA32(20, 20, 20, 255));
}

int main(void) {
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 2,
                 GAMMA_NONE, FILTERS_RESAMPLE);
    rdpq_init();
    joypad_init();

    player_t car = {150, 132, 2};

    while (true) {
        joypad_poll();
        joypad_buttons_t keys = joypad_get_buttons(JOYPAD_PORT_1);

        int step = keys.a ? 3 : car.speed;
        if (keys.d_left)  car.x -= step;
        if (keys.d_right) car.x += step;
        if (keys.d_up)    car.y -= step;
        if (keys.d_down)  car.y += step;

        if (car.x < 12) car.x = 12;
        if (car.x > SCREEN_W - 12) car.x = SCREEN_W - 12;
        if (car.y < 14) car.y = 14;
        if (car.y > SCREEN_H - 14) car.y = SCREEN_H - 14;

        surface_t *fb = display_get();
        rdpq_attach(fb, NULL);
        draw_city(&car);
        rdpq_detach();
        display_show(fb);
    }

    return 0;
}
