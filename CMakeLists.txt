cmake_minimum_required(VERSION 3.16)
project(opencv_cam_demo CXX)

# תקן קומפילציה
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- כפיית בנייה ל-ARM64 והכוונה ל-Homebrew של ARM ---
# חשוב כדי לא “לזלוג” ל-/usr/local (x86_64)
set(CMAKE_OSX_ARCHITECTURES arm64)

# ספריית Homebrew של ARM
set(HOMEBREW_PREFIX "/opt/homebrew")

# עוזר ל-CMake לחפש חבילות תחת /opt/homebrew
# (שומר גם על מה שכבר היה ב-PREFIX_PATH אם מוגדר)
set(CMAKE_PREFIX_PATH "${HOMEBREW_PREFIX};${CMAKE_PREFIX_PATH}")

# הכוונה ישירה לקובצי הקונפיג של OpenCV מ-Homebrew (ARM)
set(OpenCV_DIR "${HOMEBREW_PREFIX}/opt/opencv/lib/cmake/opencv4")

# מתעלמים במפורש מ-/usr/local כדי למנוע קישור ל-x86_64
set(CMAKE_IGNORE_PATH "/usr/local")

# --- חיפוש OpenCV ---
find_package(OpenCV REQUIRED)
message(STATUS "Found OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV_DIR: ${OpenCV_DIR}")
message(STATUS "OpenCV_INCLUDE_DIRS: ${OpenCV_INCLUDE_DIRS}")
message(STATUS "OpenCV_LIBS: ${OpenCV_LIBS}")

# --- יעד ההרצה ---
add_executable(cam
        src/main.cpp
)

# כותרות/לינקינג
target_include_directories(cam PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(cam PRIVATE ${OpenCV_LIBS})

# (אופציונלי) הדגשת RPATH לריצה דינמית אם צריך
# בדרך כלל לא נדרש ב-Homebrew, אבל זה יכול לסייע:
set_target_properties(cam PROPERTIES
        INSTALL_RPATH "${HOMEBREW_PREFIX}/lib"
        BUILD_WITH_INSTALL_RPATH TRUE
)
