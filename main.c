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

typedef struct {
  char   *name;
  double weight;
  float  value;
  enum Type type;
  
} Item;

struct Config {
  char *path_in;
  char *path_out;

  FILE *file_in;
  FILE *file_out;

  char *text;
};

typedef struct {
  double capacity;
  //rule func
  Item *items;
} Level;

int main(int argc, char *argv[]){

  if(argc < 3){
    fprintf(stderr, "Needs 3 args");
    return 1;
  }

  struct Config config = {
    .path_in  = argv[1],
    .path_out = argv[2]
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

    if(strcmp("CAPACIDADE", line) == 0 && ((Level *)levels) -> capacity == 0){
      //lv.capacity = atof(line);
    }
    
    if(strcmp("FASE", line) == 0){
      printf("==== FASE ====");

      Level *newlv = (Level *) malloc(sizeof(Level));
      
      levels = prepend_ptr(levels, (void *)newlv);
    }
    
    line = strtok(NULL, delim);
  }

  fclose(config.file_out);
  free_list(levels);
  free(config.text);
  
  return 0;
}
