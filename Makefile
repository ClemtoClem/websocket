PROJECT_NAME := WebSocket
CC        := g++
CC_VERSION:= 23
SRCDIR    := src
BUILDDIR  := build
TARGET    := $(PROJECT_NAME)
SOURCES   := $(shell find $(SRCDIR) -type f -name *.cpp)
OBJECTS   := $(patsubst $(SRCDIR)/%,$(BUILDDIR)/%,$(addsuffix .o,$(basename $(SOURCES))))
DEPS	  := $(patsubst $(SRCDIR)/%,$(BUILDDIR)/%,$(addsuffix .d,$(basename $(SOURCES))))
CFLAGS    := -std=c++$(CC_VERSION) -Wall -D_GNU_SOURCE -g -O0 -lm
# -fsanitize=address
LIB	      := -lcrypto -I $(SRCDIR)
INC		  :=

GREEN=`tput setaf 2`
RESET=`tput sgr0`

define print_green
	@echo "$(GREEN)$(1)$(RESET)"
endef

all: $(TARGET)

clean:
	rm -rf $(BUILDDIR)

count_lines:
	find . -name '*.[ch]pp' -o -name '*.c' -o -name '*.h' | xargs wc -l | tail -n 1

$(TARGET): $(BUILDDIR) $(OBJECTS)
	$(call print_green,"Linking object files...")
	@$(CC) $(OBJECTS) -o $(TARGET) $(LIB)
	$(call print_green,"$(TARGET) has been created!")

$(BUILDDIR) :
	mkdir $(BUILDDIR)

	
$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INC) -c -o $@ $<
	@$(CC) $(CFLAGS) $(INC) -M $< -MT $@ > $(@:.o=.td)
	@cp $(@:.o=.td) $(@:.o=.d); 
	@sed -e 's/#.*//' -e 's/^[^:]*: *//' -e 's/ *\\$$//' \
	-e '/^$$/ d' -e 's/$$/ :/' < $(@:.o=.td) >> $(@:.o=.d); 
	@rm -f $(@:.o=.td)

-include $(DEPS)

docs:
	@if [ ! -f Doxyfile ]; then \
		$(call print_green,"Creating default Doxygen configuration..."); \
		doxygen -g; \
		sed -i 's|^PROJECT_NAME.*|PROJECT_NAME = "$(PROJECT_NAME)"|' Doxyfile; \
		sed -i 's|^INPUT .*|INPUT = $(SRCDIR) README.md|' Doxyfile; \
		sed -i 's|^RECURSIVE .*|RECURSIVE = YES|' Doxyfile; \
		sed -i 's|^OUTPUT_DIRECTORY .*|OUTPUT_DIRECTORY = docs|' Doxyfile; \
		sed -i 's|^GENERATE_LATEX .*|GENERATE_LATEX = NO|' Doxyfile; \
		sed -i 's|^EXTRACT_ALL .*|EXTRACT_ALL = YES|' Doxyfile; \
		sed -i 's|^USE_MDFILE_AS_MAINPAGE .*|USE_MDFILE_AS_MAINPAGE = README.md|' Doxyfile; \
		sed -i 's|^EXTENSION_MAPPING .*|EXTENSION_MAPPING = md=markdown|' Doxyfile; \
		sed -i 's|^MARKDOWN_SUPPORT .*|MARKDOWN_SUPPORT = YES|' Doxyfile; \
		sed -i 's|^HAVE_DOT .*|HAVE_DOT = YES|' Doxyfile; \
		sed -i 's|^CALL_GRAPH .*|CALL_GRAPH = YES|' Doxyfile; \
		sed -i 's|^CALLER_GRAPH .*|CALLER_GRAPH = YES|' Doxyfile; \
		sed -i 's|^CLASS_DIAGRAMS .*|CLASS_DIAGRAMS = YES|' Doxyfile; \
		sed -i 's|^DOT_GRAPH_MAX_NODES .*|DOT_GRAPH_MAX_NODES = 100|' Doxyfile; \
		sed -i 's|^GENERATE_TREEVIEW .*|GENERATE_TREEVIEW = YES|' Doxyfile; \
	fi
	$(call print_green,"Generating documentation with Doxygen...")
	@doxygen Doxyfile
	$(call print_green,"Documentation generated in ./docs/html")

doc-open:
	@xdg-open docs/html/index.html || open docs/html/index.html || echo "Ouvrez docs/html/index.html manuellement"

.PHONY: clean all count_lines docs doc-open