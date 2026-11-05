APPS = ./apps
BIN = ./bin
OBJ = ./obj
INC = ./include/
SRC = ./src
DEBUG = $(SRC)/debug


HTL = hash-table-lib
RBTL = red-black-tree-lib
OPSL = on-parking-street-lib

MAIN = main
EXEC_NAME = on-parking-street


CC = gcc
ARGS = -Wall -Wextra -pedantic 

all: clean tads exec debug

tads:
	@echo "\nGerando tads!"
	$(CC) $(ARGS) -c $(SRC)/$(HTL).c  -I $(INC) -o $(OBJ)/$(HTL).o
	$(CC) $(ARGS) -c $(SRC)/$(RBTL).c  -I $(INC) -o $(OBJ)/$(RBTL).o
	$(CC) $(ARGS) -c $(SRC)/$(OPSL).c  -I $(INC) -o $(OBJ)/$(OPSL).o

exec: 
	@echo "\nGerando executavel '$(EXEC_NAME)'"
	$(CC) $(ARGS) $(APPS)/$(MAIN).c  -I $(INC) $(OBJ)/*.o -o $(BIN)/$(EXEC_NAME)
	
run:
	clear
	@$(BIN)/$(EXEC_NAME)

run_debug: 
	gdb $(DEBUG)/$(EXEC_NAME)-debug

clean: 
	@echo "Limpando diret'orios!"
	rm -Rf $(BIN)/ $(OBJ)/ $(DEBUG)/
	mkdir -p $(BIN)/ $(OBJ)/ $(DEBUG)/

debug:
	@echo "\nGerando executaveis de depuracao!"
	$(CC) -g $(ARGS) $(APPS)/$(MAIN).c $(SRC)/$(HTL).c $(SRC)/$(RBTL).c $(SRC)/$(OPSL).c  -I $(INC) -o $(DEBUG)/$(EXEC_NAME)-debug
