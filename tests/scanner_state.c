#include <assert.h>
#include <string.h>

void *tree_sitter_swift_external_scanner_create(void);
void tree_sitter_swift_external_scanner_destroy(void *payload);
unsigned tree_sitter_swift_external_scanner_serialize(void *payload, char *buffer);
void tree_sitter_swift_external_scanner_deserialize(
    void *payload,
    const char *buffer,
    unsigned length
);

int main(void) {
    void *state = tree_sitter_swift_external_scanner_create();
    assert(state != NULL);

    char serialized[4];
    const char active[4] = {0, 0, 0, 2};
    const char empty[4] = {0, 0, 0, 0};

    assert(tree_sitter_swift_external_scanner_serialize(state, serialized) == 4);
    assert(memcmp(serialized, empty, sizeof empty) == 0);

    tree_sitter_swift_external_scanner_deserialize(state, active, sizeof active);
    assert(tree_sitter_swift_external_scanner_serialize(state, serialized) == 4);
    assert(memcmp(serialized, active, sizeof active) == 0);

    tree_sitter_swift_external_scanner_deserialize(state, NULL, 0);
    assert(tree_sitter_swift_external_scanner_serialize(state, serialized) == 4);
    assert(memcmp(serialized, empty, sizeof empty) == 0);

    tree_sitter_swift_external_scanner_destroy(state);
    return 0;
}
