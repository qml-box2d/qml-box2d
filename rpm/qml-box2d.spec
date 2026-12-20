Name:       qml-box2d

Summary:    Box 2D QML module
Version:    0.0.0
Release:    1
Group:      System/Libraries
License:    zlib
URL:        https://github.com/qml-box2d/qml-box2d
Source0:    %{name}-%{version}.tar.bz2
BuildRequires:  cmake >= 3.16
BuildRequires:  gcc-c++
BuildRequires:  cmake(Qt6Quick) >= 6.5
BuildRequires:  cmake(box2d) >= 2.4.1

%description
%{summary}.

%prep
%setup -q -n %{name}-%{version}

%build
%cmake -DBUILD_EXAMPLES=OFF -DUSE_SYSTEM_BOX2D=ON -DCMAKE_SKIP_INSTALL_RPATH=ON \
    -DCMAKE_INSTALL_LIBDIR=%{_libdir}/qt6/qml
%cmake_build

%install
%cmake_install

%files
%license %{_datadir}/licenses/qmlbox2d/
%{_libdir}/qt6/qml/Box2D/
