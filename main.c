#include "game.h"

int main(void) {
    GameEngine* engine = GameEngine_getInstance();
    GameEngine_run(engine);
    return 0;
}
