#include "stdio.h"
#include "linked_list.h"

enum Type {
  NORMAL = 0, 
  MAGIC,
  TECH, 
  SURVIVAL
};

enum Rules {
  DOUBLE_MAGIC = 0,
  INT_TECH,
  DECREASE_SURVIVAL,
  TREE_BEST
};

typedef struct {
  char   *name;
  double weight;
  float  value;
  enum Type type;

  double cost_benefit;
  
} Item;


typedef struct {
  double capacity;
  enum Rules rule;
  Node *items;
  int items_counter;
  
} Level;


typedef double (*apply_rule)(double, Level *);

struct Config {
  char *path_in;
  char *path_out;

  FILE *file_in;
  FILE *file_out;

  apply_rule *rule_arr;

  char *text;
};


void destroy_nested(void *value){
  Level *inner_lst = (Level *)value;

  printf("%f", inner_lst -> capacity);
  free_list(inner_lst -> items);
  
  printf("destroy nested\n");
}

void item_printer(Node *node){
  if(node -> ptr_value != NULL){
      Item *shortcut = ((Item *)node -> ptr_value);
      printf("(Name: \"%s\" Weight: %f Value: %f Type: %d)\n", shortcut  -> name, shortcut  -> weight, shortcut  -> value, shortcut  -> type);
    }
}


/*
    final -> next = (res && i > 0) ? left : right;

    item_printer(left);
    item_printer(right);
    
    final = final -> next;
    if(res){
      left = left -> next;
      i--;
    }
    else
      right = right -> next;
 */
