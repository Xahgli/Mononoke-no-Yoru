#pragma once

#include <iostream>
#include <cmath>
#include "point3d.hpp"

template <typename DataT>
struct vec3D {
    constexpr vec3D() = default;
    constexpr vec3D(Point3D_t p) : x_(p.x), y_(p.y), z_(p.z) {}
    constexpr vec3D(DataT x, DataT y, DataT z) : x_{x}, y_{y}, z_{z} {}
    constexpr vec3D operator+(vec3D const rhs) const noexcept {
        return { x_ + rhs.x_
                , y_ + rhs.y_
                , z_ + rhs.z_
                };
    }
    
    // Sobrecargar de operadores
    constexpr vec3D operator-() const { return vec3D(-x_, -y_, -z_); }
    constexpr vec3D operator+=(vec3D const& rhs) noexcept { 
        this->x_ += rhs.x_;
        this->y_ += rhs.y_;
        this->z_ += rhs.z_;
        return *this;  
    }
    constexpr vec3D& operator-=(const vec3D& rhs) noexcept {
        *this += (-rhs); // Utiliza el operador += con el opuesto de rhs
        return *this;    // Devuelve *this como referencia para permitir encadenamiento
    }
    constexpr vec3D operator*=(DataT rhs) noexcept { 
        this->x_ *= rhs;
        this->y_ *= rhs;
        this->z_ *= rhs;
        return *this;  
    }

    constexpr vec3D operator-(vec3D const rhs) const noexcept { return this->operator+(-rhs); }
    constexpr DataT operator*(vec3D const rhs) const noexcept { return x_ * rhs.x_ + y_ * rhs.y_ + z_ * rhs.z_; }
    friend constexpr vec3D operator*(DataT const i, vec3D const rhs) noexcept { return  rhs * i; }
    constexpr vec3D operator*(DataT i) const noexcept { return {x_ * i, y_ * i, z_ * i}; }
    constexpr DataT dotProduct(vec3D const rhs) const noexcept { return x_ * rhs.x_ + y_ * rhs.y_ + z_ * rhs.z_; }
    constexpr DataT lengthSQ() const noexcept { return x_ * x_ + y_ * y_ + z_ * z_; }
    constexpr DataT length() const noexcept { return std::sqrt(lengthSQ()); }
    constexpr vec3D<DataT> normalized() const noexcept {
        DataT len = length();
        return (len > 0) ? (*this * (1 / len)) : *this;
    }
    
    constexpr vec3D crossProduct(const vec3D& rhs) const noexcept {
        return vec3D(
            y_ * rhs.z_ - z_ * rhs.y_,
            z_ * rhs.x_ - x_ * rhs.z_,
            x_ * rhs.y_ - y_ * rhs.x_
        );
    }

    // Función estática para encontrar el mínimo componente entre dos vectores
    static constexpr vec3D<DataT> min(const vec3D<DataT>& v1, const vec3D<DataT>& v2) noexcept {
        return vec3D<DataT>(
            std::min(v1.x_, v2.x_),
            std::min(v1.y_, v2.y_),
            std::min(v1.z_, v2.z_)
        );
    }

    // Función estática para encontrar el máximo componente entre dos vectores
    static constexpr vec3D<DataT> max(const vec3D<DataT>& v1, const vec3D<DataT>& v2) noexcept {
        return vec3D<DataT>(
            std::max(v1.x_, v2.x_),
            std::max(v1.y_, v2.y_),
            std::max(v1.z_, v2.z_)
        );
    }

    // Geters
    constexpr DataT& x() noexcept { return x_; }
    constexpr DataT& y() noexcept { return y_; }
    constexpr DataT& z() noexcept { return z_; }

    constexpr const DataT& x() const noexcept { return x_; }
    constexpr const DataT& y() const noexcept { return y_; }
    constexpr const DataT& z() const noexcept { return z_; }

    // Conversion a la clase Vec3d de raylib
    //constexpr operator Vector3()  const noexcept { return Vector3{ x_, y_, z_}; }
    constexpr operator Point3D_t() const noexcept { return Point3D_t{ x_, y_, z_}; }


    // Sobrecargar por defecto de todos los operadores logicos
    constexpr auto operator<=>(vec3D const&) const = default;

    constexpr DataT operator[](std::size_t index) const { 
        switch (index)
        {
        case 0:
            return x_;
            break;
        case 1:
            return y_;
            break;
        case 2:
            return z_;
            break;
        default:
            break;
        }
        return 0;
    }

    // Sobrecarga del operador <<
    friend std::ostream& operator<<(std::ostream& os, const vec3D& vec) {
        os << "(" << vec.x_ << ", " << vec.y_ << ", " << vec.z_ << ")";
        return os;
    }


private:
    DataT x_ { 0 }, y_ { 0 }, z_ { 0 };
};
