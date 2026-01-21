# -----------------------------------Makefile------------------------------------
NAME        = minishell
DEBUG       = debug
# -----------------------------------Sources-------------------------------------
HEADER      = includes/minishell.h
READLIB_X86 = /Users/$(shell whoami)/.brew/opt/readline/lib
READINC_X86 = /Users/$(shell whoami)/.brew/opt/readline/include
LINKER_X86  = -L${READLIB_X86} -I${READINC_X86} -lreadline

READLIB_ARM = /opt/homebrew/opt/readline/lib
READINC_ARM = /opt/homebrew/opt/readline/include
LINKER_ARM  = -L${READLIB_ARM} -I${READINC_ARM} -lreadline

OBJ_DIR     = objects/

SRCS        = main.c \

SRC         = ${addprefix sources/, ${SRCS}}

SRCS_EXEC	= exec.c \
			  exec_utils.c \
			  exec_utils_2.c \
			  env_exec.c \
			  init_cmd.c \
			  init_exec.c \
			  pipes.c \
			  init_redir.c \
			  init_redir_utils.c \
			  redir.c \
			  error.c \
			  error_2.c \
			  here_doc.c \

SRC_EXEC	= ${addprefix sources/exec/, ${SRCS_EXEC}}

SRCS_ENV    = init_env.c \
			  whithout_env.c \

SRC_ENV     = ${addprefix sources/env/, ${SRCS_ENV}}

SRCS_EXP    = init_expand.c \
			  init_expand_utils.c \
			  remove_quote.c \
			  quote_with_dol.c \
			  quote_with_dol_utils.c \
			  whithout_quote.c \
			  whithout_quote_utils.c \


SRC_EXP     = ${addprefix sources/expander/, ${SRCS_EXP}}

SRCS_LEX    = init_lexer.c \
			  init_lexer_utils.c \
			  check_lexer.c \
			  reorg_lexer.c \

SRC_LEX     = ${addprefix sources/lexer/, ${SRCS_LEX}}

SRCS_FREE   = free.c \

SRC_FREE    = ${addprefix sources/free/, ${SRCS_FREE}}

SRCS_SIGN   = init_sig.c \

SRC_SIGN    = ${addprefix sources/signals/, ${SRCS_SIGN}}

SRCS_BUILT  = export.c \
			  print_export.c \
			  print_export_utils.c \
			  export_utils.c \
			  export_utils2.c \
			  unset.c \
			  unset_utils.c \
			  env.c \
			  pwd.c \
			  echo.c \
			  echo_2.c \
			  exit.c \
			  cd.c \
			  cd_2.c \
			  cd_3.c \
			  cd_utils.c \
			  cd_home.c \
			  
SRC_BUILT   = ${addprefix sources/builtins/, ${SRCS_BUILT}}

SRCS_PARS   = init_parser.c \
			  init_parser_redir.c \
			  init_parser_utils.c \

SRC_PARS    = ${addprefix sources/parser/, ${SRCS_PARS}}

ALL_SRC     = ${SRC} ${SRC_ENV} ${SRC_LEX} ${SRC_FREE} ${SRC_PARS} ${SRC_EXEC} ${SRC_EXP} ${SRC_SIGN} ${SRC_BUILT}

OBJS        = ${addprefix ${OBJ_DIR}, ${ALL_SRC:.c=.o}}
# -----------------------------------Compilation---------------------------------
CC          = cc
FLAGS_ARM   = -arch arm64 -Wall -Wextra -Werror
FLAGS_X86   = -Wall -Wextra -Werror
RM          = rm -f
FSANITIZE   = -fsanitize=address -g
# ---------------------------------Librairies-----------------------------------
FT_FOLDER   = libft
FT          = ${FT_FOLDER}/libft.a
MAKE_FT     = make -s -C ${FT_FOLDER}
INCLUDES    = -I ${FT_FOLDER}/includes \
              -I ./includes
LIBRARIES   = -L./${FT_FOLDER} -lft
# ----------------------------------En LEGENDE------------------------------------
GREEN = \033[0;32m
GREEN_BOLD = \033[1;32m
RED = \033[0;31m
RED_BOLD = \033[1;31m
MAGENTA = \033[0;35m
BLUE = \033[0;34m
ORANGE = \033[0;38;5;214m
YELLOW = \033[0;33m
CLIGNOT = \033[5m
WHITE_BG = \033[47m
CLOSE = \033[0m


TOTAL_FILES    := $(words $(BASE) $(ALL_SRC))
CURRENT_FILE   := 0

define progress_bar_pipex
    @$(eval CURRENT_FILE=$(shell echo $$(($(CURRENT_FILE) + 1))))
    @printf "\r$(MAGENTA)Compiling Tout_petit_shell... ⌛⌛⌛[%-$(TOTAL_FILES)s] %d/%d $(NC)" $$(for i in $$(seq 1 $(CURRENT_FILE)); do printf "="; done) $(CURRENT_FILE) $(TOTAL_FILES)
    @if [ $(CURRENT_FILE) -eq $(TOTAL_FILES) ]; then echo "$(YELLOW)\n\nEt Ze partiiiiie 👌\n$(CLOSE)"; fi
endef

vpath %.c sources sources/env sources/hist

# -----------------------------------Rules---------------------------------------

UNAME_M := $(shell uname -m)
ifeq ($(UNAME_M), arm64)
    FLAGS := $(FLAGS_ARM)
    LINKER := ${LINKER_ARM}
else
    FLAGS := $(FLAGS_X86)
    LINKER := ${LINKER_X86}
endif

all: $(OBJ_DIR) $(NAME)

$(NAME): ${FT} ${OBJS} ${HEADER}
	@$(CC) ${OBJS} ${LIBRARIES} -o $(NAME) ${LINKER}

${FT}:
	@${MAKE_FT}

${OBJ_DIR}%.o: %.c
	@$(CC) $(FLAGS) -c $< -o $@
	$(call progress_bar_pipex)

${OBJ_DIR}:
	@mkdir -p ${OBJ_DIR}
	@mkdir -p ${OBJ_DIR}sources
	@mkdir -p ${OBJ_DIR}sources/env
	@mkdir -p ${OBJ_DIR}sources/lexer
	@mkdir -p ${OBJ_DIR}sources/free
	@mkdir -p ${OBJ_DIR}sources/parser
	@mkdir -p ${OBJ_DIR}sources/print_list
	@mkdir -p ${OBJ_DIR}sources/exec
	@mkdir -p ${OBJ_DIR}sources/expander
	@mkdir -p ${OBJ_DIR}sources/signals
	@mkdir -p ${OBJ_DIR}sources/builtins

debug: $(OBJ_DIR) ${FT} ${OBJS} ${HEADER}
	$(CC) $(FLAGS) $(FSANITIZE) ${OBJS} ${LIBRARIES} -o $(DEBUG) ${LINKER}

clean:
	@$(RM) -rf ${OBJ_DIR}
	@${MAKE_FT} clean
	@sleep 0.3
	@echo "\n$(CLIGNOT)$(BLUE)🧹🧹🧹 It's clean. 🧹🧹🧹$(CLOSE)"

fclean: clean
	@$(RM) $(NAME) $(DEBUG)
	@${MAKE_FT} fclean
	@sleep 0.6
	@printf "\n$(CLIGNOT)$(GREEN_BOLD)🌪🌪🌪   It's super clean. 🌪🌪🌪\n\n$(CLOSE)"

re: fclean all

# -----------------------------------.phony-------------------------------------
.PHONY: all clean fclean re debug bonus
