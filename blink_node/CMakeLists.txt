cmake_minimum_required(VERSION 3.16)

# Each entry is a folder whose CHILDREN are components.
# Add components/drivers/sensors here once it contains a component.
set(EXTRA_COMPONENT_DIRS
    components/drivers/actuators
    components/services
    components/system)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(blink_node)
