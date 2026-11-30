SUBDIRS = src po

AM_CPPFLAGS = -DLOCALEDIR=\"$(localedir)\"

ACLOCAL_AMFLAGS = -I m4

@DX_RULES@

all-local:	doxygen-doc

install-data-local:
	mkdir -p $(DESTDIR)/$(docdir)
	cp -a doxygen-doc/html $(DESTDIR)/$(docdir)

doxygen-doc/man/man1/guess.1:	doxygen-doc
	cp doxygen-doc/man/man1/guess.c.1 $@

man1_MANS = doxygen-doc/man/man1/guess.1

doxygen-doc: mkdir-doxygen

mkdir-doxygen:
	$(MKDIR_P) doxygen-doc

http:	doxygen-doc
	python3 -m http.server --directory $</html