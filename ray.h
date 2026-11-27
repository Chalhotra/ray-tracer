#ifndef RAY_H
#define RAY_H
#include "vec3.h"


class ray {
    public:
        ray () {}

        const point3& orig() const {
            return orig;
        }

        const vec3& dir() const {
            return dir;
        }



        point3 at(double t) const {
            return orig + t*dir;
        }
    
    private:
        point3 orig;
        vec3 dir;

};


#endif
