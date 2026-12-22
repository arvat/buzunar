CXXFLAGS ?= -O2

buzunar: buzunar.cpp
	$(CXX) $(CXXFLAGS) buzunar.cpp -o buzunar $$(fltk-config --cxxflags --ldflags)

install: buzunar
	install -Dm755 buzunar $(HOME)/.local/bin/buzunar

clean:
	rm -f buzunar

.PHONY: install clean
