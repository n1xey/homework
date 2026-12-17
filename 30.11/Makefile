CXXFLAGS = -std=c++14 -Wall -Wextra -Werror -pedantic
CPPFLAGS = -MMD -MP
OBJECTS = palka.o idraw.o pt.o segment.o rectangle.o square.o canvas.o

palka: $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

.PHONY: clean
clean:
	rm -f palka $(OBJECTS) $(OBJECTS:.o=.d)

-include $(OBJECTS:.o=.d)
