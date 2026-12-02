CXX				:= g++
INCLUDE_DIR		:= include

# Every dayN/ folder is picked up automatically.
# To list them by hand instead: DAYS := day1 day2 day3
DAYS			:= $(patsubst %/,%,$(wildcard day*/))

DEBUG_DIR 		:= debug
RELEASE_DIR		:= release

DEBUG_FLAGS		:= -std=c++23 -Wall -Wextra -g -O0 -DDEBUG -I$(INCLUDE_DIR)
RELEASE_FLAGS	:= -std=c++23 -Wall -Wextra -O2 -DNDEBUG -I$(INCLUDE_DIR)

.PHONY: all clean $(DAYS) $(DAYS:%=debug-%) $(DAYS:%=run-%) $(DAYS:%=run-debug-%)

all: $(DAYS)

# make day1
$(DAYS): %:
	mkdir -p $(RELEASE_DIR)
	$(CXX) $(RELEASE_FLAGS) $(wildcard $*/*.cpp) -o $(RELEASE_DIR)/$*

# make debug-day1
$(DAYS:%=debug-%): debug-%:
	mkdir -p $(DEBUG_DIR)
	$(CXX) $(DEBUG_FLAGS) $(wildcard $*/*.cpp) -o $(DEBUG_DIR)/$*

# make run-day1
$(DAYS:%=run-%): run-%: %
	./$(RELEASE_DIR)/$* $*/input.txt

# make run-debug-day1
$(DAYS:%=run-debug-%): run-debug-%: debug-%
	./$(DEBUG_DIR)/$* $*/input.txt

clean:
	rm -rf $(DEBUG_DIR) $(RELEASE_DIR)
