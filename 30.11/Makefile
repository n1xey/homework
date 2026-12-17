CXXFLAGS = -std=c++14 -Wall -Wextra -Werror -pedantic
CPPFLAGS = -I. -MMD -MP
OBJECTS = idraw.o pt.o segment.o rectangle.o square.o canvas.o

palka: palka.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

tests/check: tests/test.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

.PHONY: test clean
test: tests/check
	./tests/check

clean:
	rm -f palka tests/check palka.o tests/test.o $(OBJECTS) palka.d tests/test.d $(OBJECTS:.o=.d)

-include palka.d tests/test.d $(OBJECTS:.o=.d)
