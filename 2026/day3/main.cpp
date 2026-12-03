#include <fstream>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
class Grid {
private:
    size_t height_ { 0 };
    size_t width_ { 0 };
    std::vector<T> cells;

public:
    Grid(size_t m, size_t n)
        : width_(m)
        , height_(n) { };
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

    T& operator()(size_t m, size_t n) { return cells.at((m + 1) * width_ + n); };
    const T& operator()(size_t m, size_t n) const { return cells[m * width_ + n]; };
    size_t GetHeight() const { return height_; }
    size_t GetWidth() const { return width_; };

    bool InBounds(size_t m, size_t n) const { return (m * width_ + n) < cells.size(); };
};

template <typename T>
std::ostream& operator<<(std::ostream& in, const Grid<T> grid)
{
    for (size_t m { 0 }; m < grid.GetHeight(); ++m) {
        for (size_t n { 0 }; n < grid.GetWidth(); ++n) {
            std::cout << grid(m, n);
        }
        std::cout << "\n";
    }
    return in;
}

bool IsSquare(const Grid<char>& grid, size_t square_size, size_t m, size_t n)
{
    // top right
    if (grid(m, n + square_size) == '.')
        return false;
    // bottom left
    if (grid(m + square_size, n) == '.')
        return false;
    // bottom right
    if (grid(m + square_size, n + square_size) == '.')
        return false;
    return true;
}

int SquaresFromPoint(const Grid<char>& grid, size_t m, size_t n)
{
    size_t squares { 0 };
    for (int square_size { 1 };
        square_size < (grid.GetHeight() - m) && square_size < (grid.GetWidth() - n);
        ++square_size) {
        squares += IsSquare(grid, square_size, m, n);
    }
    return squares;
}

int CalculateSquares(const Grid<char>& grid)
{
    int squares { 0 };
    for (size_t m { 0 }; m < grid.GetHeight(); ++m) {
        for (size_t n { 0 }; n < grid.GetWidth(); ++n) {
            if (grid(m, n) == '#')
                squares += SquaresFromPoint(grid, m, n);
        }
    }
    return squares;
}

int main(int argc, char** argv)
{
    std::ifstream f { "input.txt" };
    if (!f) {
        std::cerr << "error reading input.txt\n";
        return 1;
    }
    Grid<char> grid { f };
    std::cout << grid;
    std::cout << "squares: " << CalculateSquares(grid) << std::endl;
    return 0;
}
