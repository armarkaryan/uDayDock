cmake_minimum_required(VERSION 3.22)

project(uDayDock VERSION 0.1.1.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Исходники лежат рядом с заголовками, а ui_*.h создаётся в каталоге сборки.
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# Исходники используют QPalette::Accent (Qt 6.6+) и QPainterStateGuard (Qt 6.9+),
# поэтому Qt 5 и более ранние версии Qt 6 не поддерживаются.
find_package(Qt6 6.9 REQUIRED COMPONENTS Widgets LinguistTools)

set(TS_FILES uDayDock_ru_RU.ts)

set(PROJECT_SOURCES
	main.cpp
	main.h
	udaydockwindow.cpp
	udaydockwindow.h
	udaydockwindow.ui
	uanalogclock.cpp
	uanalogclock.h
	uanalogclock.ui
	udaysummary.cpp
	udaysummary.h
	udaysummary.ui
)

qt_add_executable(uDayDock
	MANUAL_FINALIZATION
	${PROJECT_SOURCES}
)

# Пользовательский Android-шаблон (каталог android/ в корне проекта).
if(ANDROID)
	set_property(TARGET uDayDock APPEND PROPERTY
		QT_ANDROID_PACKAGE_SOURCE_DIR
		${CMAKE_CURRENT_SOURCE_DIR}/android)
endif()

# qt_add_translations создаёт .qm из .ts и встраивает их в ресурс :/i18n,
# который загружает main.cpp.
qt_add_translations(uDayDock
	TS_FILES ${TS_FILES}
)

target_link_libraries(uDayDock PRIVATE Qt6::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(uDayDock PROPERTIES
	MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
	MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
	MACOSX_BUNDLE TRUE
	WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS uDayDock
	BUNDLE DESTINATION .
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(uDayDock)
