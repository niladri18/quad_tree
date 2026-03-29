#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>

struct Point {
    float x;
    float y;

    Point(float x1, float y1) : x(x1), y(y1) {}
};

class Rectangle {
    float x;
    float y;
    float w;
    float h;

public:
    Rectangle() : x(0), y(0), w(0), h(0) {}

    Rectangle(float x1, float y1, float w1, float h1) : x(x1), y(y1), w(w1), h(h1) {}

    float get_x() const {
        return x;
    }

    float get_y() const {
        return y;
    }

    float get_w() const {
        return w;
    }

    float get_h() const {
        return h;
    }

    bool contains(const Point& point) const {
        return point.x >= x - w && point.x <= x + w && point.y >= y - h && point.y <= y + h;
    }
};

class QTree {
    Rectangle boundary;
    int capacity;
    bool divided = false;
    std::vector<Point> point_list;
    std::unique_ptr<QTree> ne;
    std::unique_ptr<QTree> se;
    std::unique_ptr<QTree> nw;
    std::unique_ptr<QTree> sw;

    void collect_rectangles(std::vector<Rectangle>& rectangles) const {
        rectangles.push_back(boundary);
        if (!divided) {
            return;
        }

        ne->collect_rectangles(rectangles);
        se->collect_rectangles(rectangles);
        nw->collect_rectangles(rectangles);
        sw->collect_rectangles(rectangles);
    }

    void collect_points(std::vector<Point>& points) const {
        points.insert(points.end(), point_list.begin(), point_list.end());
        if (!divided) {
            return;
        }

        ne->collect_points(points);
        se->collect_points(points);
        nw->collect_points(points);
        sw->collect_points(points);
    }

public:
    QTree(Rectangle b, int n) : boundary(b), capacity(n) {}

    void subdivide() {
        float child_width = boundary.get_w() / 2.0f;
        float child_height = boundary.get_h() / 2.0f;

        Rectangle ne_boundary(boundary.get_x() + child_width, boundary.get_y() + child_height, child_width, child_height);
        Rectangle se_boundary(boundary.get_x() + child_width, boundary.get_y() - child_height, child_width, child_height);
        Rectangle nw_boundary(boundary.get_x() - child_width, boundary.get_y() + child_height, child_width, child_height);
        Rectangle sw_boundary(boundary.get_x() - child_width, boundary.get_y() - child_height, child_width, child_height);

        ne = std::make_unique<QTree>(ne_boundary, capacity);
        se = std::make_unique<QTree>(se_boundary, capacity);
        nw = std::make_unique<QTree>(nw_boundary, capacity);
        sw = std::make_unique<QTree>(sw_boundary, capacity);
        divided = true;

        std::vector<Point> existing_points = point_list;
        point_list.clear();
        for (const Point& point : existing_points) {
            insert(point);
        }
    }

    bool insert(const Point& point) {
        if (!boundary.contains(point)) {
            return false;
        }

        if (point_list.size() < static_cast<size_t>(capacity) && !divided) {
            point_list.push_back(point);
            return true;
        }

        if (!divided) {
            subdivide();
        }

        return ne->insert(point) || se->insert(point) || nw->insert(point) || sw->insert(point);
    }

    void export_svg(const std::string& file_name, int canvas_width = 600, int canvas_height = 600) const {
        std::ofstream svg(file_name);
        if (!svg.is_open()) {
            std::cerr << "Unable to open output file: " << file_name << std::endl;
            return;
        }

        std::vector<Rectangle> rectangles;
        std::vector<Point> points;
        collect_rectangles(rectangles);
        collect_points(points);

        auto map_x = [&](float value) {
            float left = boundary.get_x() - boundary.get_w();
            float width = boundary.get_w() * 2.0f;
            return ((value - left) / width) * canvas_width;
        };

        auto map_y = [&](float value) {
            float bottom = boundary.get_y() - boundary.get_h();
            float height = boundary.get_h() * 2.0f;
            return canvas_height - (((value - bottom) / height) * canvas_height);
        };

        svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << canvas_width
            << "\" height=\"" << canvas_height << "\" viewBox=\"0 0 " << canvas_width
            << " " << canvas_height << "\">\n";
        svg << "  <rect width=\"100%\" height=\"100%\" fill=\"#f8fafc\"/>\n";

        for (const Rectangle& rectangle : rectangles) {
            float left = map_x(rectangle.get_x() - rectangle.get_w());
            float top = map_y(rectangle.get_y() + rectangle.get_h());
            float width = (rectangle.get_w() * 2.0f / (boundary.get_w() * 2.0f)) * canvas_width;
            float height = (rectangle.get_h() * 2.0f / (boundary.get_h() * 2.0f)) * canvas_height;

            svg << "  <rect x=\"" << left << "\" y=\"" << top << "\" width=\"" << width
                << "\" height=\"" << height
                << "\" fill=\"none\" stroke=\"#1f2937\" stroke-width=\"1\"/>\n";
        }

        for (const Point& point : points) {
            svg << "  <circle cx=\"" << map_x(point.x) << "\" cy=\"" << map_y(point.y)
                << "\" r=\"3\" fill=\"#dc2626\"/>\n";
        }

        svg << "</svg>\n";
    }

    void export_gnuplot(const std::string& points_file, const std::string& rectangles_file, const std::string& script_file) const {
        std::vector<Rectangle> rectangles;
        std::vector<Point> points;
        collect_rectangles(rectangles);
        collect_points(points);

        std::ofstream points_stream(points_file);
        std::ofstream rectangles_stream(rectangles_file);
        std::ofstream script_stream(script_file);

        if (!points_stream.is_open() || !rectangles_stream.is_open() || !script_stream.is_open()) {
            std::cerr << "Unable to open one or more Gnuplot output files." << std::endl;
            return;
        }

        for (const Point& point : points) {
            points_stream << point.x << " " << point.y << "\n";
        }

        for (const Rectangle& rectangle : rectangles) {
            float left = rectangle.get_x() - rectangle.get_w();
            float right = rectangle.get_x() + rectangle.get_w();
            float bottom = rectangle.get_y() - rectangle.get_h();
            float top = rectangle.get_y() + rectangle.get_h();

            rectangles_stream << left << " " << bottom << "\n";
            rectangles_stream << right << " " << bottom << "\n";
            rectangles_stream << right << " " << top << "\n";
            rectangles_stream << left << " " << top << "\n";
            rectangles_stream << left << " " << bottom << "\n\n";
        }

        float min_x = boundary.get_x() - boundary.get_w();
        float max_x = boundary.get_x() + boundary.get_w();
        float min_y = boundary.get_y() - boundary.get_h();
        float max_y = boundary.get_y() + boundary.get_h();

        script_stream << "set title 'Quadtree 2D Visualization'\n";
        script_stream << "set size ratio -1\n";
        script_stream << "set xrange [" << min_x << ":" << max_x << "]\n";
        script_stream << "set yrange [" << min_y << ":" << max_y << "]\n";
        script_stream << "set key off\n";
        script_stream << "set grid\n";
        script_stream << "plot '" << rectangles_file << "' with lines linecolor rgb '#1f2937', \\\n";
        script_stream << "     '" << points_file << "' with points pointtype 7 pointsize 1.2 linecolor rgb '#dc2626'\n";
        script_stream << "pause -1\n";
    }
};

int main(int argc, char* argv[]) {
    Point p(1, 1);
    std::cout << p.x << "," << p.y << std::endl;

    Rectangle boundary(200, 200, 200, 200);
    QTree qt(boundary, 4);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.0f, 400.0f);

    for (int i = 0; i < 100; i++) {
        qt.insert(Point(dist(gen), dist(gen)));
    }

    bool launch_gnuplot = false;
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--plot") {
            launch_gnuplot = true;
        }
    }

    const std::string svg_file = "quadtree.svg";
    const std::string points_file = "quadtree_points.dat";
    const std::string rectangles_file = "quadtree_rectangles.dat";
    const std::string script_file = "quadtree_plot.gnuplot";

    qt.export_svg(svg_file);
    qt.export_gnuplot(points_file, rectangles_file, script_file);

    std::cout << "SVG written to " << svg_file << std::endl;
    std::cout << "Gnuplot files written to " << script_file << std::endl;

    if (launch_gnuplot) {
        int gnuplot_status = system((std::string("gnuplot -persist ") + script_file).c_str());
        if (gnuplot_status != 0) {
            std::cerr << "Unable to launch gnuplot automatically. Run: gnuplot -persist " << script_file << std::endl;
        }
    } else {
        std::cout << "Run with --plot to open the Gnuplot window automatically." << std::endl;
    }

    return 0;
}
