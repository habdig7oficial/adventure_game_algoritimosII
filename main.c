#include "stdio.h"
#include "stdlib.h"
#include "string.h"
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
  
} Item;


typedef struct {
  double capacity;
  enum Rules rule;
  Node *items;
} Level;


typedef double (*apply_rule)(int, Level *);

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

double magic_rule(int weight, Level *lv){

}

double tech_rule(int weight, Level *lv){
  
}

double survival_rule(int weight, Level *lv){
  
}

double best_rule(int weight, Level *lv){
  
}



int main(int argc, char *argv[]){

  if(argc < 3){
    fprintf(stderr, "Needs 3 args");
    return 1;
  }

  apply_rule rules[] = {
    [DOUBLE_MAGIC] magic_rule,
    [INT_TECH] tech_rule,
    [DECREASE_SURVIVAL] survival_rule,
    [TREE_BEST] best_rule
  };
  
  struct Config config = {
    .path_in  = argv[1],
    .path_out = argv[2],
    .rule_arr = rules
  };

  config.file_in = fopen(config.path_in, "r");
  config.file_out = fopen(config.path_out, "w");

  if(!config.file_in || !config.file_out){
    fprintf(stderr, "Could not read file");
    return 1;
  }
  
  printf("%s %s", config.path_in, config.path_out);

  fseek(config.file_in, 0, SEEK_END);

  long size = ftell(config.file_in);
  rewind(config.file_in);

  config.text = (char *) malloc(size);

  fread(config.text, 1, size, config.file_in);

  fclose(config.file_in);

  char *delim = "\n:,";
  
  char *line = strtok(config.text, delim);

  Node *levels = NULL;
  
  while(line != NULL){
    printf("%s\n", line);

    if(strcmp("CAPACIDADE", line) == 0){
      line = strtok(NULL, delim);
      ((Level *)levels -> ptr_value) -> capacity = atof(line);
       printf("==== CAPACITY ====");
    }
    else if(strcmp("FASE", line) == 0){
      printf("==== FASE ====");

      Level *new_lv = (Level *) malloc(sizeof(Level));
      
      levels = prepend_ptr(levels, (void *)new_lv);
      ((Level *) levels -> ptr_value) -> items = NULL;
    }
    else if(strcmp("REGRA", line) == 0){
       line = strtok(NULL, delim);
       line++;
       if(strcmp("MAGICOS_VALOR_DOBRADO", line) == 0)
	 ((Level *)levels -> ptr_value) -> rule = DOUBLE_MAGIC;
       else if(strcmp("TECNOLOGICOS_INTEIROS", line) == 0)
	 ((Level *)levels -> ptr_value) -> rule = INT_TECH;
       else if(strcmp("SOBREVIVENCIA_DESVALORIZADA", line) == 0)
	 ((Level *)levels -> ptr_value) -> rule = DECREASE_SURVIVAL;
       else if(strcmp("TRES_MELHORES_VALOR_PESO", line) == 0)
	 ((Level *)levels -> ptr_value) -> rule = TREE_BEST;
     }
    else if(strcmp("ITEM", line) == 0){
      printf("==== ITEM ====");
      line = strtok(NULL, delim);
      Item  *new_item = (Item *) malloc(sizeof(Item));

      new_item -> name = line;
      line = strtok(NULL, delim);
      new_item -> weight = atof(line);
      line = strtok(NULL, delim);
      new_item -> value = atof(line);
      line = strtok(NULL, delim);

      line++;
      if(strcmp("normal", line) == 0)
	new_item -> type = NORMAL; 
      else if(strcmp("magico", line) == 0)
	new_item -> type = MAGIC; 
      else if(strcmp("tecnologico", line) == 0)
	new_item -> type = TECH; 
      else if(strcmp("sobrevivencia", line) == 0)
	new_item -> type = SURVIVAL; 
      
      
      printf("type '%s' |", line);

      ((Level *) levels -> ptr_value) -> items = prepend_ptr(((Level *) levels -> ptr_value) -> items, (void *)new_item);
      
    }
    
    line = strtok(NULL, delim);
  }
  /*
  Node *aux = levels;
  while(aux){
    printf("%f rule %d", ((Level *)aux -> ptr_value) -> capacity, ((Level *)aux -> ptr_value) -> rule);
    print_list(((Level *)aux -> ptr_value) -> items, item_printer);
    aux = aux -> next;
    }*/

  fclose(config.file_out);
  free_nested(levels, destroy_nested);
  free(config.text);
  
  return 0;
}
