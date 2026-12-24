CXXFLAGS ?= -O2
SYSTEM := $(shell uname)

# On macOS the program needs FLTK 1.3 from Homebrew, also if a newer one is installed.
ifeq ($(SYSTEM),Darwin)
FLTK_CONFIG ?= $(shell brew --prefix fltk@1.3)/bin/fltk-config
else
FLTK_CONFIG ?= fltk-config
endif

buzunar: buzunar.cpp
	$(CXX) -std=c++17 $(CXXFLAGS) buzunar.cpp -o buzunar $$($(FLTK_CONFIG) --cxxflags --ldflags)

install: buzunar
	mkdir -p $(HOME)/.local/bin
	install -m 755 buzunar $(HOME)/.local/bin/buzunar

# macOS only: a program to put in the Applications folder
app: buzunar
	mkdir -p Buzunar.app/Contents/MacOS
	cp buzunar Buzunar.app/Contents/MacOS/Buzunar
	printf '%s\n' '<?xml version="1.0" encoding="UTF-8"?>' \
	  '<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">' \
	  '<plist version="1.0"><dict>' \
	  '<key>CFBundleName</key><string>Buzunar</string>' \
	  '<key>CFBundleExecutable</key><string>Buzunar</string>' \
	  '<key>CFBundleIdentifier</key><string>local.buzunar</string>' \
	  '<key>CFBundlePackageType</key><string>APPL</string>' \
	  '<key>CFBundleShortVersionString</key><string>1.0</string>' \
	  '<key>NSHighResolutionCapable</key><true/>' \
	  '</dict></plist>' > Buzunar.app/Contents/Info.plist

clean:
	rm -rf buzunar Buzunar.app

.PHONY: install app clean
