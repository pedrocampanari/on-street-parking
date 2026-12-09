APPS = ./apps
BIN = ./bin
OBJ = ./obj
INC = ./include/
SRC = ./src
DEBUG = $(SRC)/debug

LLL = linked-list-lib
HTL = hash-table-lib
RBTL = red-black-tree-lib
OPSL = on-street-parking-lib
SL = structures-lib

_IL = integration-lib
_LLL = $(SRC)/$(HTL)
_HTL = $(SRC)/$(HTL)
_RBTL = $(SRC)/$(RBTL)
_OPSL = $(SRC)/$(_IL)
_SL = $(SRC)/$(_IL)

MAIN = main
EXEC_NAME = on-street-parking


CC = gcc
ARGS = -Wall -Wextra -pedantic -fsanitize=address

all: clean tads exec debug

tads:
	@echo "\nGerando tads!"
	$(CC) $(ARGS) -c $(_LLL)/$(LLL).c  -I $(INC) -o $(OBJ)/$(LLL).o
	$(CC) $(ARGS) -c $(_HTL)/$(HTL).c  -I $(INC) -o $(OBJ)/$(HTL).o
	$(CC) $(ARGS) -c $(_RBTL)/$(RBTL).c  -I $(INC) -o $(OBJ)/$(RBTL).o
	$(CC) $(ARGS) -c $(_OPSL)/$(OPSL).c  -I $(INC) -o $(OBJ)/$(OPSL).o
	$(CC) $(ARGS) -c $(_SL)/$(SL).c  -I $(INC) -o $(OBJ)/$(SL).o


exec: 
	@echo "\nGerando executavel '$(EXEC_NAME)'"
	$(CC) $(ARGS) $(APPS)/$(MAIN).c  -I $(INC) $(OBJ)/*.o -o $(BIN)/$(EXEC_NAME) -lm
	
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
	$(CC) -g $(ARGS) $(APPS)/$(MAIN).c \
		$(_LLL)/$(LLL).c \
		$(_HTL)/$(HTL).c \
		$(_RBTL)/$(RBTL).c \
		$(_OPSL)/$(OPSL).c \
		$(_SL)/$(SL).c \
		-I $(INC) -o $(DEBUG)/$(EXEC_NAME)-debug -lm
