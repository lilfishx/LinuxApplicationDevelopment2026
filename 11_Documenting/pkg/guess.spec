Name:           guess
Version:        1.0.1
Release:        alt1
Summary:        A utility for guesing picked numbers
Group:          Other
License:        MIT
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/08_Packaging
Source:         %name-%version.tar.gz

Packager: Repository Clone <clone@altlinux.org>

BuildRequires:  make gcc gettext-devel doxygen autoconf automake autoconf-archive python3


%description
This is a standard Unix command line internationalized game where the 
computer attempts to deduce the number you have picked.

%prep
%setup -q

%build
%configure --enable-doxygen-man
%make_build

%install
mkdir -p %buildroot

make install DESTDIR=%buildroot

%find_lang %{name}

%files -f %{name}.lang
%{_bindir}/guess
%_man1dir/*
%_docdir/%name

%changelog
* Sun Nov 1 2026 Repository Clone <clone@altlinux.org> 1.0.1-alt1
- Add man, html docs and --help
