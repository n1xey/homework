CXXFLAGS += -Wall -Wextra -std=c++14
CPPFLAGS += -MMD -MP
SRCS := $(wildcard *.cpp)
OBJS := $(SRCS:.cpp=.o)

.PHONY: run clean
run: paint
	@./paint

paint: $(OBJS)
	$(CXX) $^ -o $@

clean:
	$(RM) paint $(OBJS) $(OBJS:.o=.d)

-include $(OBJS:.o=.d)
