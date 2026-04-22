#pragma once
#include <cstdint>
#include <vector>
#include <stdexcept>

#include "point3d.hpp"


struct Path_t {
    using value_type        = Point3D_t;
    using container_type    = std::vector<value_type>;
    using init_list         = std::initializer_list<value_type>;
    using iterator          = std::vector<value_type>::iterator;

    Path_t(init_list l) : m_waypoints{l} {}

    Path_t(container_type l) : m_waypoints{l} {}

    iterator begin() { return m_waypoints.begin(); }
    iterator end()   { return m_waypoints.end();   }

    bool amIEmpty() { return m_waypoints.size() == 0;}

    container_type m_waypoints;
};