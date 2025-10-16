#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#define NOB_EXPERIMENTAL_DELETE_OLD
#include "nob.h"

#define BUILD ".build"
#define SRC "."
static Cmd cmd = {0};

int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    cmd_append(&cmd, "test", "-d", ".build");
    if (!cmd_run(&cmd)) {
        cmd_append(&cmd, "mkdir", ".build");
        if (!cmd_run(&cmd)) return 1;
    }

    cmd_append(&cmd, "test", "-f", BUILD"/.gitignore");
    if (!cmd_run(&cmd)) {
        cmd_append(&cmd, "printf", "*");
        if (!cmd_run(&cmd, .stdout_path = BUILD"/.gitignore")) return 1;
    }

    cmd_append(&cmd, "gcc", "-Wall", "-Wextra", "-ggdb", "-std=c99");
    // cmd_append(&cmd, "-Wno-unused-parameter");
    // cmd_append(&cmd, "-Wno-unused-variable");
    cmd_append(&cmd, "-o", BUILD"/test", SRC"/test.c");
    if (!cmd_run(&cmd)) return 1;

    cmd_append(&cmd, BUILD"/test");
    if (!cmd_run(&cmd)) return 1;

    return 0;
}
