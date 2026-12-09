#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int32_t key;
    struct Node *left;
    struct Node *right;
} Node;

struct AvlSet {
    Node *root;
};

static Node *create_node(int32_t key) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) {
        exit(1);
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static void free_tree(Node *node) {
    if (!node) {
        return;
    }
    free_tree(node->left);
    free_tree(node->right);
    free(node);
}

static Node *insert_node(Node *node, int32_t key) {
    if (!node) {
        return create_node(key);
    }
    if (key < node->key) {
        node->left = insert_node(node->left, key);
    } else if (key > node->key) {
        node->right = insert_node(node->right, key);
    }
    return node;
}

static Node *find_min(Node *node) {
    while (node->left) {
        node = node->left;
    }
    return node;
}

static Node *delete_node(Node *node, int32_t key) {
    if (!node) {
        return NULL;
    }
    if (key < node->key) {
        node->left = delete_node(node->left, key);
    } else if (key > node->key) {
        node->right = delete_node(node->right, key);
    } else {
        if (!node->left && !node->right) {
            free(node);
            return NULL;
        }
        if (!node->left) {
            Node *temp = node->right;
            free(node);
            return temp;
        }
        if (!node->right) {
            Node *temp = node->left;
            free(node);
            return temp;
        }
        Node *temp = find_min(node->right);
        node->key = temp->key;
        node->right = delete_node(node->right, temp->key);
    }
    return node;
}

AvlSet *avlset_create(void) {
    AvlSet *set = (AvlSet *)malloc(sizeof(AvlSet));
    if (!set) {
        return NULL;
    }
    set->root = NULL;
    return set;
}

void avlset_clear(AvlSet *set) {
    if (!set) {
        return;
    }
    free_tree(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (!set) {
        return;
    }
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (!set) {
        return;
    }
    set->root = insert_node(set->root, key);
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (!set) {
        return;
    }
    set->root = delete_node(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (!set) {
        return false;
    }
    Node *cur = set->root;
    while (cur) {
        if (key < cur->key) {
            cur = cur->left;
        } else if (key > cur->key) {
            cur = cur->right;
        } else {
            return true;
        }
    }
    return false;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set || !result) {
        return false;
    }
    bool found = false;
    Node *cur = set->root;
    while (cur) {
        if (cur->key > key) {
            *result = cur->key;
            found = true;
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return found;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (!set || !result) {
        return false;
    }
    bool found = false;
    Node *cur = set->root;
    while (cur) {
        if (cur->key < key) {
            *result = cur->key;
            found = true;
            cur = cur->right;
        } else {
            cur = cur->left;
        }
    }
    return found;
}

bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return false;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0;
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}
