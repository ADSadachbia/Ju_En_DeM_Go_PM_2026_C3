#include "ui.h"
#include <locale.h>

int main(void) {
    setlocale(LC_ALL, "");
    Game g;
    game_init(&g);
    ui_init();
    ui_run(&g);
    ui_shutdown();
    return 0;
}
