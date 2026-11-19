struct vector3
{
    float x = 0.f;
    float y = 0.f;
    float z = 0.f;

    // default constructor
    vector3 ()
    {
        // its litterly already set up lol
    }

    // standard constructor
    vector3 (float x, float y, float z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    // operators:

    // vector to vector:
    vector3 operator+ (vector3 other)
    {
        vector3 result = *this;
        result.x += other.x;
        result.y += other.y;
        result.z += other.z;
        return result;
    }

    vector3 operator- (vector3 other)
    {
        vector3 result = *this;
        result.x -= other.x;
        result.y -= other.y;
        result.z -= other.z;
        return result;
    }

    vector3 operator* (vector3 other)
    {
        vector3 result = *this;
        result.x *= other.x;
        result.y *= other.y;
        result.z *= other.z;
        return result;
    }

    vector3 operator/ (vector3 other)
    {
        vector3 result = *this;
        result.x /= other.x;
        result.y /= other.y;
        result.z /= other.z;
        return result;
    }

    // vector to float:
    vector3 operator* (float scalar)
    {
        vector3 result = *this;
        result.x *= scalar;
        result.y *= scalar;
        result.z *= scalar;
        return result;
    }

    vector3 operator/ (float scalar)
    {
        vector3 result = *this;
        result.x /= scalar;
        result.y /= scalar;
        result.z /= scalar;
        return result;
    }

    // self operation equivelents:

    // vector to vector versions:
    void operator*= (vector3 other)
    {
        *this = *this * other;
    }

    void operator/= (vector3 other)
    {
        *this = *this / other;
    }

    void operator+= (vector3 other)
    {
        *this = *this + other;
    }

    void operator-= (vector3 other)
    {
        *this = *this - other;
    }

    // vector to float versions:

    void operator*= (float scalar)
    {
        *this = *this * scalar;
    }

    void operator/= (float scalar)
    {
        *this = *this / scalar;
    }

    float dist(vector3 other)
    {
        return std::sqrt(((this->x - other.x) * (this->x - other.x)) + ((this->y - other.y) * (this->y - other.y)) + ((this->z - other.z) * (this->z - other.z)));
    }
};