#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

list_t *list_alloc(void) {
    list_t *list = (list_t *)malloc(sizeof(list_t));
    if (list != NULL) {
        list->head = NULL;
    }
    return list;
}

void list_free(list_t *l) {
    if (l == NULL) {
        return;
    }
    node_t *curr = l->head;
    while (curr != NULL) {
        node_t *next = curr->next;
        free(curr);
        curr = next;
    }
    free(l);
}

int list_length(list_t *l) {
    if (l == NULL) {
        return 0;
    }
    int count = 0;
    node_t *curr = l->head;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

void list_add_to_back(list_t *l, elem value) {
    if (l == NULL) {
        return;
    }
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    if (new_node == NULL) {
        return;
    }
    new_node->value = value;
    new_node->next = NULL;

    if (l->head == NULL) {
        l->head = new_node;
        return;
    }
    node_t *curr = l->head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = new_node;
}

void list_add_to_front(list_t *l, elem value) {
    if (l == NULL) {
        return;
    }
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    if (new_node == NULL) {
        return;
    }
    new_node->value = value;
    new_node->next = l->head;
    l->head = new_node;
}

void list_add_at_index(list_t *l, elem value, int index) {
    if (l == NULL || index < 0) {
        return;
    }
    if (index == 0) {
        list_add_to_front(l, value);
        return;
    }
    node_t *curr = l->head;
    for (int i = 0; i < index - 1 && curr != NULL; i++) {
        curr = curr->next;
    }
    if (curr == NULL) {
        return;
    }
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    if (new_node == NULL) {
        return;
    }
    new_node->value = value;
    new_node->next = curr->next;
    curr->next = new_node;
}

elem list_remove_from_back(list_t *l) {
    if (l == NULL || l->head == NULL) {
        return -1;
    }
    if (l->head->next == NULL) {
        elem val = l->head->value;
        free(l->head);
        l->head = NULL;
        return val;
    }
    node_t *prev = NULL;
    node_t *curr = l->head;
    while (curr->next != NULL) {
        prev = curr;
        curr = curr->next;
    }
    elem val = curr->value;
    prev->next = NULL;
    free(curr);
    return val;
}

elem list_remove_from_front(list_t *l) {
    if (l == NULL || l->head == NULL) {
        return -1;
    }
    node_t *old_head = l->head;
    elem val = old_head->value;
    l->head = old_head->next;
    free(old_head);
    return val;
}

elem list_remove_at_index(list_t *l, int index) {
    if (l == NULL || l->head == NULL || index < 0) {
        return -1;
    }
    if (index == 0) {
        return list_remove_from_front(l);
    }
    node_t *prev = NULL;
    node_t *curr = l->head;
    for (int i = 0; i < index && curr != NULL; i++) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL || prev == NULL) {
        return -1;
    }
    elem val = curr->value;
    prev->next = curr->next;
    free(curr);
    return val;
}

elem list_get_elem_at(list_t *l, int index) {
    if (l == NULL || index < 0) {
        return -1;
    }
    node_t *curr = l->head;
    for (int i = 0; i < index && curr != NULL; i++) {
        curr = curr->next;
    }
    if (curr == NULL) {
        return -1;
    }
    return curr->value;
}

char *listToString(list_t *l) {
    static char out[1024];
    out[0] = '\0';
    if (l == NULL || l->head == NULL) {
        snprintf(out, sizeof(out), "NULL");
        return out;
    }
    size_t offset = 0;
    node_t *curr = l->head;
    while (curr != NULL && offset < sizeof(out) - 1) {
        int written = snprintf(out + offset, sizeof(out) - offset, "%d->", curr->value);
        if (written < 0) {
            break;
        }
        offset += (size_t)written;
        curr = curr->next;
    }
    if (offset < sizeof(out) - 5) {
        snprintf(out + offset, sizeof(out) - offset, "NULL");
    }
    return out;
}
