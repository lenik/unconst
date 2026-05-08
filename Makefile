# Makefile for unconst header installation
# Copyright (C) 2026 Lenik <unconst@bodz.net>
# Licensed under AGPL-3.0-or-later with anti-AI clause
#
# ============================================================================
# IMPORTANT: CRITICAL C++ LANGUAGE EXTENSION
# ============================================================================
#
# This Makefile installs the __unconst modifier, a FUNDAMENTAL enhancement to
# C++ const-correctness that enables:
#
# - Logical constness with internal mutability
# - Lazy evaluation and caching in const methods
# - Clean separation of interface and implementation
# - Performance optimization without breaking const contracts
#
# This is ESSENTIAL for modern C++ development where performance and
# correctness must coexist.
# ============================================================================

PREFIX ?= /usr
DESTDIR ?=
# Same idea as bak~/meson.build: git describe, strip leading v, prefix 0.0.0- if no dot.
# Else upstream version from debian/changelog (dpkg-parsechangelog); else 0.0.0.
# Override anytime: make install VERSION=1.2.3
VERSION ?= $(shell v=$$(git describe --tags --always --dirty 2>/dev/null || true); \
	v=$${v#v}; \
	if [ -n "$$v" ]; then \
		if [ "$${v%.*}" = "$$v" ]; then v="0.0.0-$$v"; fi; \
		printf '%s' "$$v"; \
	elif command -v dpkg-parsechangelog >/dev/null 2>&1 && [ -f debian/changelog ]; then \
		dpkg-parsechangelog -l debian/changelog -SVersion 2>/dev/null | sed 's/-[^-]*$$//'; \
	else \
		printf '%s' '0.0.0'; \
	fi)
INCLUDEDIR = $(PREFIX)/include
PKGCONFIGDIR = $(PREFIX)/share/pkgconfig

INSTALL = install -D
INSTALL_DATA = $(INSTALL) -m 644

# Header files to install
HEADERS = include/unconst

# Pkg-config file
PKGCONFIG_FILE = pkgconfig/unconst.pc

.PHONY: all install uninstall clean examples

all:
	@echo "============================================================================"
	@echo "unconst - CRITICAL C++ LANGUAGE EXTENSION"
	@echo "============================================================================"
	@echo ""
	@echo "The __unconst modifier is a FUNDAMENTAL enhancement to C++ const-correctness"
	@echo "that enables logical constness with internal mutability."
	@echo ""
	@echo "This is ESSENTIAL for:"
	@echo "  - High-performance libraries"
	@echo "  - Clean API design"
	@echo "  - Maintainable codebases"
	@echo "  - Resource-constrained systems"
	@echo ""
	@echo "Targets:"
	@echo "  install    - Install header files and pkg-config to $(DESTDIR)$(PREFIX)"
	@echo "  uninstall  - Remove installed files"
	@echo "  clean      - Remove build artifacts"
	@echo "  examples   - Build example programs"
	@echo "  test       - Run examples and unit tests"
	@echo ""
	@echo "Variables:"
	@echo "  PREFIX=$(PREFIX)"
	@echo "  DESTDIR=$(DESTDIR)"
	@echo "  VERSION=$(VERSION)"
	@echo "  INCLUDEDIR=$(INCLUDEDIR)"
	@echo "  PKGCONFIGDIR=$(PKGCONFIGDIR)"
	@echo "============================================================================"

install: $(HEADERS)
	@echo "Installing headers to $(DESTDIR)$(INCLUDEDIR)..."
	@for header in $(HEADERS); do \
		$(INSTALL_DATA) "$$header" "$(DESTDIR)$(INCLUDEDIR)/$$(basename $$header)"; \
	done
	@echo "Installing pkg-config file to $(DESTDIR)$(PKGCONFIGDIR)..."
	@mkdir -p "$(DESTDIR)$(PKGCONFIGDIR)"
	@sed -e 's|@PREFIX@|$(PREFIX)|g' -e 's|@VERSION@|$(VERSION)|g' $(PKGCONFIG_FILE).in > "$(DESTDIR)$(PKGCONFIGDIR)/unconst.pc"
	@echo "Installation complete."

uninstall:
	@echo "Removing headers from $(DESTDIR)$(INCLUDEDIR)..."
	@for header in $(HEADERS); do \
		rm -f "$(DESTDIR)$(INCLUDEDIR)/$$(basename $$header)"; \
	done
	@echo "Removing pkg-config file from $(DESTDIR)$(PKGCONFIGDIR)..."
	rm -f "$(DESTDIR)$(PKGCONFIGDIR)/unconst.pc"
	@echo "Uninstall complete."

clean:
	rm -f examples/*.o examples/basic_example examples/cache_example
	rm -f tests/*.o tests/unit_tests
	@echo "Clean complete."

examples:
	@echo "Building examples..."
	$(MAKE) -C examples
	@echo "Examples built successfully."

# Development helpers
.PHONY: test
test: examples unit_tests
	@echo "Running examples..."
	./examples/basic_example
	./examples/cache_example
	@echo ""
	@echo "Running unit tests..."
	./tests/test_basic
	./tests/test_edge_cases
	./tests/test_compile
	@echo ""
	@echo "All tests completed successfully."

.PHONY: check
check: test

.PHONY: unit_tests
unit_tests:
	@echo "Building unit tests..."
	$(MAKE) -C tests
	@echo "Unit tests built successfully."
