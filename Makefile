CXX = g++-11
CXXFLAGS = -std=c++20 -Wall -MMD -g -O3

TARGET = $(firstword $(MAKECMDGOALS))

ifeq ($(TARGET),)
    TARGET = all_targets
endif

ifeq ($(TARGET), clean)
    CLEAN_TARGET = 1
endif

ifeq ($(CLEAN_TARGET), 1)
    SRC =
    OBJECTS =
    DEPENDS =
else
    ifeq ($(TARGET), all_targets)
        MAIN_SRC_BREAKOUT = breakout.cc
        MAIN_SRC_SPACE = space.cc
        OBJ_TO_LINK_BREAKOUT = $(filter-out space.o, $(OBJECTS))
        OBJ_TO_LINK_SPACE = $(filter-out breakout.o, $(OBJECTS))
    else ifeq ($(TARGET), breakout)
        MAIN_SRC = breakout.cc
        OBJ_TO_LINK = $(filter-out space.o, $(OBJECTS))
    else ifeq ($(TARGET), space)
        MAIN_SRC = space.cc
        OBJ_TO_LINK = $(filter-out breakout.o, $(OBJECTS))
    else
        $(error Invalid target: $(TARGET))
    endif

    SRC = $(filter-out $(MAIN_SRC_BREAKOUT) $(MAIN_SRC_SPACE), $(wildcard *.cc))
    SRC += $(MAIN_SRC_BREAKOUT) $(MAIN_SRC_SPACE)
    OBJECTS = $(SRC:.cc=.o)
    DEPENDS = $(OBJECTS:.o=.d)
endif

.PHONY: all_targets breakout space clean

all_targets: breakout space

breakout: ${MAIN_SRC_BREAKOUT:.cc=.o} ${OBJ_TO_LINK_BREAKOUT}
	${CXX} ${CXXFLAGS} -o breakout $^ -lncurses

space: ${MAIN_SRC_SPACE:.cc=.o} ${OBJ_TO_LINK_SPACE}
	${CXX} ${CXXFLAGS} -o space $^ -lncurses

-include ${DEPENDS}

clean:
	rm -f *.o *.d breakout space

