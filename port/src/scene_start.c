/* --start-scene G,N (test runs): the first scene the game selects other than the menu backdrop (8,3) becomes (G,N).
 * Final (8,4) is in no menu: only aire08Boss's script selects it, once the boss is won. With this option any
 * mission's launch from the house map starts it instead. Without the option the wrapper changes nothing. */
#include "game.h"
#include "platform.h"
#include "bonus_levels.h"

static int g_started;

/* "G,N" as two small decimal numbers; 0 when the text is not that. */
static int parse_scene(const char *text, s32 *group, s32 *number)
{
    s32 v[2] = {0, 0};
    int k = 0;
    int digits = 0;
    for (; *text != '\0'; text++) {
        if (*text >= '0' && *text <= '9' && v[k] < 100) {
            v[k] = v[k] * 10 + (*text - '0');
            digits++;
        } else if (*text == ',' && k == 0 && digits > 0) {
            k = 1;
            digits = 0;
        } else {
            return 0;
        }
    }
    if (k != 1 || digits == 0) return 0;
    *group = v[0];
    *number = v[1];
    return 1;
}

void SceneStart_Select(s32 group, s32 number)
{
    const char *want = host_arg("--start-scene");
    s32 g, n;
    if (want != NULL && !g_started && group != -1 && number != -1 && !(group == 8 && number == 3)) {
        g_started = 1;
        if (parse_scene(want, &g, &n)) {
            port_log("start-scene: (%d,%d) selected in place of (%d,%d)\n", (int)g, (int)n, (int)group, (int)number);
            group = g;
            number = n;
        } else {
            port_log("start-scene: \"%s\" is not G,N; ignored\n", want);
        }
    }
    BonusLevels_Select(&group, &number); /* a bonus entry of the Kitchen: its level's own slot */
    Scene_Select(group, number);
    BonusLevels_Selected(); /* and its file from the bonus folder */
}
