#include <fstream>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
class Grid {
private:
    int height_ { 0 };
    int width_ { 0 };
    std::vector<T> cells;

public:
    Grid(int m, int n)
        : height_(m)
        , width_(n) { };
    Grid(std::ifstream& f)
    {
        for (std::string line; std::getline(f, line);) {
            if (line.empty())
                continue;
            ++height_;
            if (width_ == 0)
                width_ = line.size();
            for (auto c : line)
                cells.push_back(c);
        }
    };

    T& operator()(int m, int n) { return cells.at(m * width_ + n); };
    const T& operator()(int m, int n) const { return cells[m * width_ + n]; };
    int GetHeight() const { return height_; }
    int GetWidth() const { return width_; };

    bool InBounds(int m, int n) const
    {
        return m >= 0 && n >= 0 && m < height_ && n < width_;
    };
};

template <typename T>
std::ostream& operator<<(std::ostream& in, const Grid<T>& grid)
{
    for (int m { 0 }; m < grid.GetHeight(); ++m) {
        for (int n { 0 }; n < grid.GetWidth(); ++n) {
            std::cout << grid(m, n);
        }
        std::cout << "\n";
    }
    return in;
}

bool IsSquare(const Grid<char>& grid, int square_size, int m, int n)
{
    if (!grid.InBounds(m + square_size, n + square_size))
        return false;
    // top right
    if (grid(m, n + square_size) != '#')
        return false;
    // bottom left
    if (grid(m + square_size, n) != '#')
        return false;
    // bottom right
    if (grid(m + square_size, n + square_size) != '#')
        return false;
    return true;
}

bool IsRotatedSquare(const Grid<char>& grid, int rotation,
    int square_size, int m, int n)
{
    // top right
    if (!grid.InBounds(m + rotation, n + square_size - rotation) || grid(m + rotation, n + square_size - rotation) != '#')
        return false;
    // bottom left
    if (!grid.InBounds(m + square_size - rotation, n - rotation) || grid(m + square_size - rotation, n - rotation) != '#')
        return false;
    // bottom right
    if (!grid.InBounds(m + square_size, n + square_size - (rotation * 2)) || grid(m + square_size, n + square_size - (rotation * 2)) != '#')
        return false;
    return true;
}

int SquaresFromPoint(const Grid<char>& grid, int m, int n, bool rotated = false)
{
    int squares { 0 };
    for (int square_size { 1 };
        square_size < (grid.GetWidth());
        ++square_size) {
        if (!rotated)
            squares += IsSquare(grid, square_size, m, n);
        else {
            for (int rot { 1 }; rot <= square_size; ++rot)
                squares += IsRotatedSquare(grid, rot, square_size, m, n);
        }
    }
    return squares;
}

int CalculateSquares(const Grid<char>& grid, bool rotated = false)
{
    int squares { 0 };
    for (int m { 0 }; m < grid.GetHeight(); ++m) {
        for (int n { 0 }; n < grid.GetWidth(); ++n) {
            if (grid(m, n) == '#')
                squares += SquaresFromPoint(grid, m, n, rotated);
        }
    }
    return squares;
}

int main()
{
    std::ifstream f { "input.txt" };
    if (!f) {
        std::cerr << "error reading input.txt\n";
        return 1;
    }
    Grid<char> grid { f };
    std::cout << grid;
    std::cout << "squares: " << CalculateSquares(grid) << std::endl;
    std::cout << "squares + rotated: " << CalculateSquares(grid, true) << std::endl;
    return 0;
}
