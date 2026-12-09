#include "red-black-tree-lib.h"
#include <stdlib.h>
#include <stdio.h>

Tree *create_tree_rb(int type) {
    Tree* t = NULL;
    t = (Tree *) malloc(sizeof(Tree));
    t->root = NULL;
    t->nil = create_node_rb();
    t->nil->father = t->nil;
    t->nil->right = t->nil;
    t->nil->left = t->nil;
    t->nil->color = BLACK;

    t->root = t->nil;
    t->type = type;
    t->n = 0;
    
    return (t == NULL)? NULL: t;
}

RBNode * create_node_rb() {
    RBNode * n = (RBNode *) malloc (sizeof (RBNode));
    if (n == NULL) {
        printf("ERR: Erro ao criar nó - 'create_node_rb'\n");
        return NULL;
    }

    n->father = NULL;
    n->left = NULL; 
    n->right = NULL;
    n->s = NULL;
    n->color = RED;

    return n;
}

int compare_rb(Tree * t, Space * p, Space * n) {
    if (t->type == 0 && p->size != n->size) {
        if (p->size < n->size) {
            return -1;
        }
        return 1;
    }

    if (p->pos != n->pos) {
        if (p->pos < n->pos) {
            return -1;
        }
        return 1;
    }
    return 0;
}

void insertion_rb(Tree * t, Space * s) {
    if (t == NULL){
        printf("ERR: Arvore nula\n");
        return;
    }

    if (s == NULL) {
        printf("ERR: Vaga Nula\n");
        return;
    }

    RBNode * z = create_node_rb();
    if (z == NULL) {
        return;
    }

    z->s = s;
    z->left = t->nil;
    z->right = t->nil;

    RBNode *y = t->nil;
    RBNode *x = t->root;



    while (x != t->nil) {
        y = x;
        if (compare_rb(t, z->s, x->s) < 0) {
            x = x->left;
        } else {
            x = x->right;
        }
    }

    z->father = y;
    if (y == t->nil) {
        t->root = z; 
    } else {
        if (compare_rb(t, z->s, y->s) < 0) {
            y->left = z;
        } else {
            y->right = z;
        }
    }

    while (z->father->color == RED) {
        if (z->father == z->father->father->left) {
            RBNode *uncle = z->father->father->right;
            if (uncle->color == RED) {
                z->father->color = BLACK;
                uncle->color = BLACK;
                z->father->father->color = RED;
                z = z->father->father;
            } else {
                if (z == z->father->right) {
                    z = z->father;
                    left_rot_rb(t, z);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                right_rot_rb(t, z->father->father);
            }
        } else {
            RBNode *uncle = z->father->father->left;
            if (uncle->color == RED) {
                z->father->color = BLACK;
                uncle->color = BLACK;
                z->father->father->color = RED;
                z = z->father->father;
            } else {
                if (z == z->father->left) {
                    z = z->father;
                    right_rot_rb(t, z);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                left_rot_rb(t, z->father->father);
            }
        }
    }
    t->root->color = BLACK;
    t->n++;
}

void merge_space_rb(Tree * t, Tree * u, Space * s) {
    s->v = NULL;
    RBNode * sucessor = query_space3_rb(u, s->pos);
    if (sucessor != NULL && sucessor->s->v == NULL) {
        Space * right = sucessor->s;
        RBNode * node = search_rb(t, right);

        if (node != NULL) {
            delete_rb(t, node);
        }
        delete_rb(u, sucessor);
        s->size += right->size;
        free(right);
    }

    RBNode * antecessor = query_space2_rb(u, s->pos);
    if (antecessor != NULL && antecessor->s->v == NULL) {
        Space * left = antecessor->s;
        RBNode * node = search_rb(t, left);

        if (node != NULL) {
            delete_rb(t, node);
        }
        delete_rb(u, antecessor);

        s->pos = left->pos;
        s->size += left->size;
        free(left);
    }

    insertion_rb(t, s);
}

RBNode * query_space3_rb (Tree * t, int pos) {
    RBNode * s = NULL;
    RBNode * r = t->root;

    while (r != t->nil) {
        if (r->s->pos > pos) {
            s = r;
            r = r->left;
        } else {
            r = r->right;
        }
    }
    return s;
}

RBNode * query_space2_rb (Tree * t, int pos) {
    RBNode * s = NULL;
    RBNode * r = t->root;

    while (r != t->nil) {
        if (r->s->pos < pos) {
            s = r;
            r = r->right;
        } else {
            r = r->left;
        }
    }
    return s;
}

RBNode * query_space_rb(Tree * t, Vehicle *v) {
    RBNode * s = NULL;
    RBNode * r = t->root;

    if (r == t->nil){
        return NULL;
    }

    while (r != t->nil) {
        if (r->s->size >= v->size) {
            s = r;
            r = r->left;
        } else {
            r = r->right;
        }
    }

    return s;
}

void searchForSpace(Tree * t, Tree * u, Vehicle * v, WaitingList * wl) {
    
    RBNode * n = query_space_rb(t, v);
    if (n == NULL) {
        printf("\nERR: Nenhuma vaga disponivel, adicionando na lista de espera!\n");
        add_ll(wl->list, v);
        printf("\nLISTA DE ESPERA: \n");
        print_ll(wl->list);
        return;
    }

    int leftover = n->s->size - v->size;

    n->s->v = v;
    v->space = n->s;
    n->s->size = v->size;

    delete_rb(t, n);

    if (leftover > 0) {
        Space * s = create_space(v->space->pos + v->size, leftover);
        insertion_rb(t, s);
        insertion_rb(u, s);

    }

    printf("\nGOOD: Veículo estacionado.\n");
}

RBNode *search_rb(Tree *t, Space * k) {
    RBNode * x = t->root;

    while (x != t->nil ) {
        int compare = compare_rb(t, k, x->s);
        if (compare == 0) {
            return x;
        }

        if (compare < 0) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    return NULL;
}


void left_rot_rb(Tree *t, RBNode * x) {
    RBNode * y = x->right;
    x->right = y->left;

    if (y->left != t->nil) {
        y->left->father = x;
    }

    y->father = x->father;

    if(x->father == t->nil) {
        t->root = y;
    } else if (x == x->father->left) {
        x->father->left = y;
    } else {
        x->father->right = y;
    }
    y->left = x;
    x->father = y;
}

void right_rot_rb(Tree *t, RBNode *y){
    RBNode *x = y->left;
    y->left = x->right;

    if (x->right != t->nil) {
        x->right->father = y;
    }
    
    x->father = y->father;

    if(y->father == t->nil) {
        t->root = x;
    } else if (y == y->father->right) {
        y->father->right = x;
    } else {
        y->father->left = x;
    }
    x->right = y;
    y->father = x;
}

RBNode * tree_sucessor(Tree * t, RBNode * z) {
    while (z->left != t->nil) {
        z = z->left;
    }
    return z;
}

void delete_rb(Tree * t, RBNode * z) {
    RBNode * y = z; 
    RBNode * x;

    Color ycolor = y->color;

    if (z->left == t->nil) {
        x = z->right; 
        transplant_rb(t, z, z->right);
    } else if (z->right == t->nil) {
        x = z->left; 
        transplant_rb(t, z, z->left);
    } else {
        y = tree_sucessor(t, z->right);
        ycolor = y->color;
        x = y->right;
        
        if (y->father == z) {
            x->father = y;
        } else {
            transplant_rb(t, y, y->right);
            y->right = z->right;
            y->right->father = y;
        }

        transplant_rb(t, z, y);
        y->left = z->left;
        y->left->father = y;
        y->color = z->color;

    } 

    if (ycolor == BLACK) {
        delete_fixup_rb(t, x);
    }
    t->n--;
    free(z);
}

void transplant_rb(Tree * t, RBNode * u, RBNode *v) {
    if(u->father == t->nil){
        t->root = v;
    } else if (u == u->father->left) {
        u->father->left = v;
    } else {
        u->father->right = v;
    }
    v->father = u->father;
}

void delete_fixup_rb(Tree * t, RBNode * x) {
    while (x != t->root && x->color == BLACK) {
        if (x == x->father->left) {
            RBNode * w = x->father->right;
            if (w->color == RED) {
                w->color = BLACK;
                x->father->color = RED;
                left_rot_rb(t, x->father);
                w = x->father->right;
            }
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->father;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK; 
                    w->color = RED;
                    right_rot_rb(t, w);
                    w = x->father->right;
                }
                w->color = x->father->color;
                x->father->color = BLACK;
                w->right->color = BLACK;
                left_rot_rb(t, x->father);
                x = t->root;
            }
        } else {
            RBNode * w = x->father->left;
            if (w->color == RED) {
                w->color = BLACK;
                x->father->color = RED;
                right_rot_rb(t, x->father);
                w = x->father->left;
            }
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED;
                x = x->father;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK; 
                    w->color = RED;
                    left_rot_rb(t, w);
                    w = x->father->left;
                }
                w->color = x->father->color;
                x->father->color = BLACK;
                w->left->color = BLACK;
                right_rot_rb(t, x->father);
                x = t->root;
            }
        }
    }
    x->color = BLACK;
}

int coalescing_rb (Tree * t, RBNode * r) {
    if (r == t->nil) {
        return 0;
    }
    if (coalescing_rb(t, r->left)) {
        return 1;
    }
    if (r->father != t->nil && r->father != NULL && r->father->s != NULL && r->s != NULL) {
        if (r->father->s->v == NULL && r->s->v == NULL) {
            RBNode * f = r->father;

            int size = r->s->size + f->s->size;
            int id = (r->s->id < f->s->id) ? r->s->id : f->s->id;
            delete_rb(t, r);
            
            
            if (t->type == 1) {
                f->s->size = size;
                f->s->id = id;
            } else {
                int pos = (r->s->pos < f->s->pos) ? r->s->pos : f->s->pos;
                Space * s = create_space(pos, size);
                s->id = id;
                s->v = NULL;

                delete_rb(t, f);
                insertion_rb(t, s);
            }

        
            return 1;
        }
    }
    return coalescing_rb(t, r->right);
}

int remove_node_rb(Tree * t, Tree * u, RBNode * n) {
    if (n != t->nil && n != NULL) {
        n->s->v = NULL;
        while(coalescing_rb(t, t->root));

        if(n->s != NULL) {
            insertion_rb(u, n->s);
        }
        return 1;
    } else {
        return 0;
    }
}

int occupied_rb(Tree * t, RBNode * r) {
    if (r == t->nil) {
        return 0;
    }

    float a = (r->s->v != NULL)? r->s->size : 0;
    return a + occupied_rb(t, r->left) + occupied_rb(t, r->right);
}

void print_rb(Tree  * t, RBNode * r, int i) {
    if (r == t->nil) {
        return;
    }

    print_rb(t, r->right, i + 1); 
    for (int j = 0; j < i; j++) {
        printf("\t");
    }
    printf("%.2f (%.2f) (%c)\n", r->s->size/100.0, r->s->pos/100.0, r->color == RED ? 'R' : 'B');
    print_rb(t, r->left, i + 1);
}

void inOrderPrint(Tree * t, RBNode * r) {
    if (r == t->nil){
        return;
    }
    inOrderPrint(t, r->left);    
    if (r->s != NULL) {
        if (r->s->v == NULL) {
            printf("[%s %.2f]","livre", r->s->size/100.0);
        } else  { 
            printf("[%d %.2f]", r->s->v->id, r->s->size/100.0);
        }
    }
    inOrderPrint(t, r->right);    
}

void free_node_rb(Tree * t, RBNode * r) {
    if (r == t->nil) {
        return;
    }
    free_node_rb(t, r->left);
    free_node_rb(t, r->right);

    if (t->type == 1) {
        free(r->s);
    }
    free(r);
}

void free_rb(Tree * t) {
    if (t == NULL) {
        return;
    }
    free_node_rb(t, t->root);
    free(t);
}