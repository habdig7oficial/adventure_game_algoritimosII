#include "stdlib.h"
#include "string.h"
#include "definitions.h"


Node *slice_after(Node *lst, int len){
  Node *slice = lst;
  for(int i = 0; i < len / 2; i++)
    slice = slice -> next;
  
  return slice;
}

typedef bool (*comparator)(Node *, Node *);
Node *merge_sort(Node *lst, int len, comparator c){
  if(len <= 1)
    return lst;
  printf("MERGE SORT: %d \n\n", len);
  print_list(lst, item_printer);

  Node *left = merge_sort(lst, len / 2, c);
  Node *right = merge_sort(slice_after(lst, len), len / 2 + len % 2, c);

  bool res = c(left, right);
  Node *final = res ? left : right;
  Node *bg = res ? left : right;
  int i = len;
  
  if(res){
    left = left -> next;
    i--;
  }
  else
    right = right -> next;

  /*
  printf("cmp: %s %f %f\n", c(left, right)? "right" : "left", ((Item *)left -> ptr_value) -> cost_benefit,  ((Item *)right -> ptr_value) -> cost_benefit);
  print_list(left, item_printer);
  printf("right begin-----\n");
  print_list(right, item_printer);
  printf("-----\n");*/

  while(i > 0 && right != NULL){
    res = c(left, right);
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
  }
  
  return bg;
}

bool cmp(Node *l, Node *r){
  Item *left = (Item *)l -> ptr_value;
  Item *right = (Item *)r -> ptr_value;

  return right -> cost_benefit > left -> cost_benefit;
}

void cost_benefit(Node *elements, int len){
  Node *items = elements;

  printf("LENGTH %d\n", len);

  while(items != NULL){
    ((Item *)items -> ptr_value) -> cost_benefit = ((Item *)items -> ptr_value) -> value / ((Item *)items -> ptr_value) -> weight;

    printf("Cost Benefit %f = %f / %f\n", ((Item *)items -> ptr_value) -> cost_benefit, ((Item *)items -> ptr_value) -> value, ((Item *)items -> ptr_value) -> weight);
 
    items = items -> next;
  }

  merge_sort(elements, len, cmp);
  
  /*
   printf("\n\n\nComplete: %d", len);
   print_list(elements, item_printer);
   printf("\n\n\nAfter: %d", len);
   print_list(slice_after(elements, len), item_printer);
   printf("----\n");*/
}

double magic_rule(double limit, Level *lv){
  Node *items = lv -> items;

  while(items != NULL){

    if(((Item *)items -> ptr_value) -> type == MAGIC)
      ((Item *)items -> ptr_value) -> value *= 2;
    
    printf("DOUBLE VAL %f \n", ((Item *)items -> ptr_value) -> value);
    
    items = items -> next;
  }

  cost_benefit(lv -> items, lv -> items_counter);
  
  return 1;
}

double tech_rule(double limit, Level *lv){
  cost_benefit(lv -> items, lv -> items_counter);
}

double survival_rule(double limit, Level *lv){
  Node *items = lv -> items;

  while(items != NULL){

    if(((Item *)items -> ptr_value) -> type == SURVIVAL)
      ((Item *)items -> ptr_value) -> value -= ((Item *)items -> ptr_value) -> value * 0.2;
    
    printf("SURVIVAL %f \n", ((Item *)items -> ptr_value) -> value);
    
    items = items -> next;
  }

  print_list(lv -> items, item_printer);
  cost_benefit(lv -> items, lv -> items_counter);
  
}

double best_rule(double limit, Level *lv){
  cost_benefit(lv -> items, lv -> items_counter);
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
      
      printf("==== FASE %p ====");
      if(levels)
	config.rule_arr[((Level *) levels -> ptr_value) -> rule](2, ((Level *) levels -> ptr_value));
      Level *new_lv = (Level *) malloc(sizeof(Level));
      
      levels = prepend_ptr(levels, (void *)new_lv, NULL);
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

      ((Level *) levels -> ptr_value) -> items = prepend_ptr(((Level *) levels -> ptr_value) -> items, (void *)new_item, &((Level *) levels -> ptr_value) -> items_counter);
      
    }
    
    line = strtok(NULL, delim);
  }
  config.rule_arr[((Level *) levels -> ptr_value) -> rule](2, ((Level *) levels -> ptr_value));
  /*
  Node *aux = levels;
  while(aux){
    printf("%f rule %d", ((Level *)aux -> ptr_value) -> capacity, ((Level *)aux -> ptr_value) -> rule);
    print_list(((Level *)aux -> ptr_value) -> items, item_printer);
    aux = aux -> next;
    }
  */
		       
  fclose(config.file_out);
  free_nested(levels, destroy_nested);
  free(config.text);
  
  return 0;
}
