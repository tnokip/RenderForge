# pragma once
#include <cmath>
#include <ostream>


namespace rf
{

struct vec3
{
    float x, y, z;
    
    vec3 operator+(const vec3& other) const
    {
        return {x+other.x,  y+other.y, z+other.z};
    }

    vec3 operator-() const
    {
        return {-x, -y, -z};
    }


    vec3 operator-(const vec3& other) const
    {
        return {x-other.x,  y-other.y, z-other.z};
    }

    vec3 operator*(float s) const
    {
        return {x*s,  y*s, z*s};
    }


    float length() const
    {
        float r = std::sqrt(x*x + y*y + z*z);
        return r;
    }

    vec3 normalized() const
    {
        float r = length();
        
        if(r==0) return { 0, 0, 0};

        return {x/r, y/r, z/r};
    }

};

inline float dotp(const vec3 &a,const vec3 &b)
{
    return  a.x*b.x + a.y*b.y + a.z*b.z ;
}

inline vec3 crossp(const vec3 &a,const vec3 &b)
{
    float x0 = a.y*b.z - a.z*b.y;
    float y0 = a.x*b.z - a.z*b.x;
    float z0 = a.x*b.y - a.y*b.x;
    return { x0, -y0, z0};
}

inline vec3 rotateX(const vec3 &v, float a)
{
    const float c = std::cos(a), s = std::sin(a);
    return {v.x, v.y*c - v.z*s, v.y*s + v.z*c};
}

inline vec3 rotateY(const vec3 &v, float a)
{
    const float c = std::cos(a), s = std::sin(a);
    return {v.x*c + v.z*s , v.y, -v.x*s + v.z*c};
}

inline std::ostream& operator<<(std::ostream& os, const vec3 &v)
{
    return os << '(' << v.x << "," << v.y << "," << v.z << ')';
}

}
