// The maze in my README. A GitHub Action compiles this file and runs it once per move:
//
//   g++ -std=c++20 -O2 me.cpp -o me
//   ./me move left someone     play one move, save it, redraw the board
//   ./me draw                  redraw without moving
//   ./me new                   start again from an empty score
//
// It reads and writes maze/state.txt, draws maze/board-<n>.svg, and replaces the part of README.md between
// the two maze comments. Everything else in the README is written by hand.

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "hershey.hpp"

using namespace std;
namespace fs = std::filesystem;

// ---------------------------------------------------------------- the maze

// Letters and # are walls, o is the hole in the R, dots are the ++ he eats, digits are my projects.
constexpr int W = 21, H = 7;
using Map = array<string, H>;
const Map MAZE = {
    ".....2...............",
    ".TTT.I.MMMMM.U.U.RRR.",
    ".#T1.I.M3M.M.U.U.RoR.",
    ".#T#.I.M.M.M.U.U.RRR.",
    ".#T#.I.M.M.M.U4U.R5R.",
    ".#T#.I.M.M.M.UUU.R.R.",
    ".....................",
};

const array<string, 5> PROJECT = {"bike", "ring", "voxels", "panel", "trophy"};
const array<string, 2> BUG = {"segfault", "off-by-one"};

struct Pos {
    int x = 0, y = 0;
    bool operator==(const Pos&) const = default;
};
const array<string, 4> WAY = {"left", "up", "down", "right"};
const array<Pos, 4> STEP = {{{-1, 0}, {0, -1}, {0, 1}, {1, 0}}};

constexpr int BUG_PACE = 3;  // the bugs take one step for every three of mine
const Pos START = {4, 6};
const array<Pos, 2> HOME = {{{16, 0}, {12, 0}}};

Pos next(Pos p, int dir) { return {p.x + STEP[dir].x, p.y + STEP[dir].y}; }

bool isOpen(Pos p) {
    if (p.x < 0 || p.y < 0 || p.x >= W || p.y >= H) return false;
    char m = MAZE[p.y][p.x];
    return m == '.' || isdigit(m);
}

// ---------------------------------------------------------------- the game

struct Game {
    int c = 0, best = 0, level = 1, moves = 0, tick = 0, brave = 0;
    Pos me = START, was = START;  // was: where the last move began
    int dir = 3;
    array<Pos, 2> bug = HOME;
    Map map = MAZE;
};

enum class End { junction, wall, crashed, cleared };
struct Result {
    End end = End::junction;
    int ate = 0;
    string killer;
    vector<string> projects, squashed;
};

// First step of the shortest path between two cells.
Pos towards(Pos from, Pos to) {
    if (from == to) return from;
    array<array<bool, W>, H> seen{};
    queue<Pos> q;
    q.push(to);
    seen[to.y][to.x] = true;
    while (!q.empty()) {
        Pos p = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            Pos n = next(p, d);
            if (n == from) return p;
            if (isOpen(n) && !seen[n.y][n.x]) seen[n.y][n.x] = true, q.push(n);
        }
    }
    return from;
}

// segfault goes straight for me. off-by-one goes where I was one move ago.
Pos target(const Game& g, int bug) {
    if (g.brave) return HOME[bug];
    return bug == 0 ? g.me : g.was;
}

// One move: run until there is a choice to make. Every step along the way is kept in `film` for the replay.
Result play(Game& g, int dir, vector<Game>& film) {
    Result r;
    if (!isOpen(next(g.me, dir))) {
        r.end = End::wall;
        return r;
    }
    g.moves++;
    g.was = g.me;
    while (true) {
        const Pos before = g.me;
        const auto bugsBefore = g.bug;
        g.dir = dir;
        g.me = next(g.me, dir);
        g.tick++;

        char& here = g.map[g.me.y][g.me.x];
        if (here == '.') {
            g.c++;
            r.ate++;
        } else if (isdigit(here)) {
            g.c += 10;
            g.brave = 4;
            r.projects.push_back(PROJECT[here - '1']);
        }
        here = ' ';

        if (g.tick % BUG_PACE == 0)
            for (int i = 0; i < 2; i++) g.bug[i] = towards(g.bug[i], target(g, i));

        for (int i = 0; i < 2; i++) {
            bool swapped = g.bug[i] == before && bugsBefore[i] == g.me;
            if (g.bug[i] != g.me && !swapped) continue;
            if (g.brave) {
                g.c += 10;
                g.bug[i] = HOME[i];
                r.squashed.push_back(BUG[i]);
            } else if (r.killer.empty()) {
                r.killer = BUG[i];
            }
        }
        g.best = max(g.best, g.c);
        film.push_back(g);

        if (!r.killer.empty()) {
            for (int i = 0; i < 4; i++) film.push_back(g);  // let it sink in
            g.me = g.was = START, g.dir = 3, g.bug = HOME, g.c = 0, g.brave = 0;
            film.push_back(g);
            r.end = End::crashed;
            return r;
        }

        bool empty = true;
        for (auto& row : g.map) empty = empty && row.find_first_of(".12345") == string::npos;
        if (empty) {
            g.level++;
            g.map = MAZE;
            g.map[g.me.y][g.me.x] = ' ';
            g.bug = HOME;
            film.push_back(g);
            r.end = End::cleared;
            break;
        }

        int ways = 0, only = 0;
        for (int d = 0; d < 4; d++)
            if (d != 3 - dir && isOpen(next(g.me, d))) ways++, only = d;
        if (ways != 1) break;
        dir = only;
    }
    if (g.brave) g.brave--;
    return r;
}

// ---------------------------------------------------------------- saving

// The save is a position plus the last few moves, so the board can replay how it got here.
constexpr size_t REPLAY = 8;
struct Save {
    Game from;
    vector<pair<string, string>> moves;  // direction, player
    string bestBy = "-";
};

ostream& operator<<(ostream& o, const Save& s) {
    const Game& g = s.from;
    o << "c " << g.c << "\nbest " << g.best << "\nlevel " << g.level << "\nmoves " << g.moves << "\ntick " << g.tick
      << "\nbrave " << g.brave << "\nme " << g.me.x << ' ' << g.me.y << ' ' << g.dir
      << "\nwas " << g.was.x << ' ' << g.was.y;
    for (Pos b : g.bug) o << "\nbug " << b.x << ' ' << b.y;
    o << "\nbestBy " << s.bestBy << "\nmap\n";
    for (auto row : g.map) {
        for (char& ch : row) ch = ch == ' ' ? '_' : ch;
        o << row << '\n';
    }
    for (auto& [dir, who] : s.moves) o << "move " << dir << ' ' << who << '\n';
    return o;
}

istream& operator>>(istream& in, Save& s) {
    Game& g = s.from;
    string key;
    int bugs = 0;
    while (in >> key) {
        if (key == "c") in >> g.c;
        else if (key == "best") in >> g.best;
        else if (key == "level") in >> g.level;
        else if (key == "moves") in >> g.moves;
        else if (key == "tick") in >> g.tick;
        else if (key == "brave") in >> g.brave;
        else if (key == "me") in >> g.me.x >> g.me.y >> g.dir;
        else if (key == "was") in >> g.was.x >> g.was.y;
        else if (key == "bug" && bugs < 2) in >> g.bug[bugs].x >> g.bug[bugs].y, bugs++;
        else if (key == "bestBy") in >> s.bestBy;
        else if (key == "move") {
            auto& m = s.moves.emplace_back();
            in >> m.first >> m.second;
        } else if (key == "map")
            for (auto& row : g.map) {
                in >> row;
                for (char& ch : row) ch = ch == '_' ? ' ' : ch;
            }
    }
    return in;
}

int dirOf(const string& name) {
    for (int d = 0; d < 4; d++)
        if (WAY[d] == name) return d;
    return -1;
}

string slurp(const fs::path& p) {
    ifstream f(p, ios::binary);
    return {istreambuf_iterator<char>(f), {}};
}
void spit(const fs::path& p, const string& text) { ofstream(p, ios::binary) << text; }

// ---------------------------------------------------------------- drawing

constexpr int CELL = 40, LEFT = 18, TOP = 38;
constexpr int WIDTH = W * CELL + 2 * LEFT, HEIGHT = TOP + H * CELL + 66;
constexpr double TICK = 0.15, HOLD = 4.5;  // seconds

const string YELLOW = "#FFCC00", RED = "#EE3B24", GREEN = "#00FF00", MAGENTA = "#FF4DFF", CREAM = "#FFF8EE";

int px(int x) { return LEFT + x * CELL + CELL / 2; }
int py(int y) { return TOP + y * CELL + CELL / 2; }

struct Text {
    string path;
    int width = 0;
};
Text hershey(const string& s) {
    Text t;
    for (char ch : s) {
        const char* g = HERSHEY[ch - ' '];
        const int left = g[0] - 'R', right = g[1] - 'R';
        bool pen = false;
        for (g += 2; *g;) {
            if (*g == ' ') {
                pen = false;
                g++;
                continue;
            }
            t.path += format("{}{} {}", pen ? "L" : "M", t.width + g[0] - 'R' - left, g[1] - 'R' - 9);
            pen = true;
            g += 2;
        }
        t.width += right - left;
    }
    return t;
}
// (x, y) is the left end of the baseline. A capital is 21 units tall.
string text(double x, double y, double scale, const string& s, const string& colour, double weight = 2) {
    return format(R"svg(<path transform="translate({:.1f} {:.1f}) scale({})" d="{}" stroke="{}" stroke-width="{:.2f}"/>)svg", x, y,
                  scale, hershey(s).path, colour, weight / scale);
}

// A detection: box, filled label, black text. `below` hangs the label under the box.
string detection(const string& label, const string& colour, bool below = false) {
    const double scale = 0.62, width = hershey(label).width * scale + 8;
    const int r = 21, h = 21, top = below ? r - 1 : -r - h + 1;
    return format(R"svg(<rect x="{}" y="{}" width="{}" height="{}" stroke="{}" stroke-width="2"/>)svg", -r, -r, 2 * r, 2 * r, colour) +
           format(R"svg(<rect x="{}" y="{}" width="{:.1f}" height="{}" fill="{}"/>)svg", -r - 1, top, width, h, colour) +
           text(-r + 3, top + h - 4.5, scale, label, "#000", 1.8);
}

// Turns "value at frame i" into CSS keyframes, skipping frames where nothing changes.
struct Film {
    const vector<Game>& frames;
    double total = (frames.size() - 1) * TICK + HOLD;
    string css = {};

    double at(double frame) const { return 100 * frame * TICK / total; }

    template <class F>
    void steps(const string& name, F value) {
        css += format("@keyframes {}{{", name);
        string last;
        for (size_t i = 0; i < frames.size(); i++)
            if (string v = value(frames[i]); v != last) css += format("{:.2f}%{{{}}}", at(i), v), last = v;
        css += format("to{{{}}}}}", last);
    }

    // Movement. `every` is how many ticks one cell takes. fps > 0 makes it jump along like a real detector.
    template <class F>
    void path(const string& name, F pos, int every, int fps = 0) {
        css += format("@keyframes {}{{", name);
        auto key = [&](double when, Pos p, int ticks) {
            css += format("{:.2f}%{{transform:translate({}px,{}px)", when, px(p.x), py(p.y));
            if (fps && ticks) css += format(";animation-timing-function:steps({})", max(1, int(ticks * TICK * fps + .5)));
            css += "}";
        };
        vector<pair<size_t, Pos>> stops = {{0, pos(frames[0])}};
        for (size_t i = 1; i < frames.size(); i++)
            if (frames[i].tick % every == 0 || pos(frames[i]) != stops.back().second || i + 1 == frames.size())
                stops.push_back({i, pos(frames[i])});
        for (size_t i = 0; i < stops.size(); i++) {
            auto [f, p] = stops[i];
            if (i > 0 && i + 1 < stops.size()) {  // same speed before and after: not needed
                auto [f0, a] = stops[i - 1];
                auto [f1, b] = stops[i + 1];
                bool straight = p.x - a.x == b.x - p.x && p.y - a.y == b.y - p.y && f - f0 == f1 - f;
                if (straight && !jumped(a, p)) continue;
            }
            if (i > 0 && jumped(stops[i - 1].second, p)) key(at(f) - .01, stops[i - 1].second, 0);
            size_t n = i + 1;
            while (n + 1 < stops.size() && stops[n + 1].second.x - stops[n].second.x == stops[n].second.x - stops[n - 1].second.x &&
                   stops[n + 1].second.y - stops[n].second.y == stops[n].second.y - stops[n - 1].second.y &&
                   stops[n + 1].first - stops[n].first == stops[n].first - stops[n - 1].first)
                n++;
            key(at(f), p, n < stops.size() ? int(stops[n].first - f) : 0);
        }
        Pos end = pos(frames.back());
        css += format("to{{transform:translate({}px,{}px)}}}}", px(end.x), py(end.y));
    }
    static bool jumped(Pos a, Pos b) { return abs(a.x - b.x) + abs(a.y - b.y) > 1; }
};

string board(const vector<Game>& frames) {
    const Game& now = frames.back();
    Film film{.frames = frames};
    ostringstream out;

    // An element that sits where it is now, and plays keyframes `name` if animation is allowed.
    auto actor = [&](const string& name, Pos p, const string& inside) {
        out << format(R"svg(<g class="a" style="animation-name:{};transform:translate({}px,{}px)">{}</g>)svg", name, px(p.x), py(p.y), inside);
    };
    auto shown = [](bool on) { return on ? "opacity:1"s : "opacity:0"s; };

    // letters: one fat stroke through the cells of each wall
    string walls, blocks;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            char m = MAZE[y][x];
            if (!isalpha(m) && m != '#') continue;
            if (m == 'o' || m == 'R') continue;  // the R gets its curves below
            string& d = m == '#' ? blocks : walls;
            bool right = x + 1 < W && MAZE[y][x + 1] == m, down = y + 1 < H && MAZE[y + 1][x] == m;
            if (right) d += format("M{} {}h{}", px(x), py(y), CELL);
            if (down) d += format("M{} {}v{}", px(x), py(y), CELL);
        }
    out << format(R"svg(<path d="{}" stroke="#3A3A44" stroke-width="30"/><path d="{}" stroke="#000" stroke-width="26"/>)svg", blocks, blocks);
    out << format(R"svg(<path d="{}" stroke="{}" stroke-width="37" stroke-linecap="square" stroke-linejoin="miter"/>)svg", walls, RED);
    out << format(R"svg(<path transform="translate({} {})" fill="{}" fill-rule="evenodd" d="M0 0H76C103 0 117 15 117 41V66C117 83 110 92 97 97 110 101 117 109 117 124V197H80V117H37V197H0zM37 37V80H68Q80 80 80 68V49Q80 37 68 37z"/>)svg",
                  px(17) - 18.5, py(1) - 18.5, RED);

    // the ++ on the floor
    auto plus = [](int x, int y) { return format("M{} {}h12m-6-6v12", px(x) - 6, py(y)); };
    string still;
    int id = 0;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            if (MAZE[y][x] != '.') continue;
            auto here = [&](const Game& g) { return g.map[y][x] == '.'; };
            bool changes = false;
            for (auto& f : frames) changes = changes || here(f) != here(now);
            if (!changes && here(now)) still += plus(x, y);
            if (!changes) continue;
            string name = format("d{}", id++);
            film.steps(name, [&](const Game& g) { return shown(here(g)); });
            out << format(R"svg(<path class="s" style="animation-name:{};{}" d="{}" stroke="{}" stroke-width="4"/>)svg", name, shown(here(now)),
                          plus(x, y), YELLOW);
        }
    out << format(R"svg(<path d="{}" stroke="{}" stroke-width="4"/>)svg", still, YELLOW);

    film.css += format("@keyframes wait{{0%{{opacity:0}}{:.2f}%,to{{opacity:1}}}}", film.at(frames.size() - 1));

    // projects, boxed and labelled
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            char m = MAZE[y][x];
            if (!isdigit(m)) continue;
            const string& name = PROJECT[m - '1'];
            auto here = [&](const Game& g) { return g.map[y][x] == m; };
            film.steps(name, [&](const Game& g) { return shown(here(g)); });
            string art = slurp("maze/art/" + name + ".svg");
            art = art.substr(art.find('>') + 1);
            art = art.substr(0, art.rfind("</svg>"));
            out << format(R"svg(<g class="s" style="animation-name:{};{}"><g transform="translate({} {})">)svg", name, shown(here(now)), px(x), py(y))
                << format(R"svg(<g transform="translate(-17 -17) scale(1.0625)">{}</g>{}</g></g>)svg", art, detection(name, GREEN, m == '1' || m == '5'));
        }

    // the bugs
    film.steps("scared", [](const Game& g) { return format("color:{}", g.brave ? "#8A8A99" : MAGENTA); });
    for (int i = 0; i < 2; i++) {
        string move = format("b{}", i), box = format("bb{}", i);
        auto pos = [&](const Game& g) { return g.bug[i]; };
        film.path(move, pos, BUG_PACE);
        film.path(box, pos, BUG_PACE, 13);
        out << format(R"svg(<g class="s" style="animation-name:scared;color:{}">)svg", now.brave ? "#8A8A99" : MAGENTA);
        actor(move, now.bug[i],
              R"svg(<g stroke="currentColor" stroke-width="2.6"><path class="legs" d="M-13-9l7 5M-15 1h8M-13 11l7-5"/><path class="legs" d="M13-9l-7 5M15 1H7M13 11l-7-5"/>)svg"
              R"svg(<path d="M-4-12l-3-4M4-12l3-4"/></g><ellipse cy="2" rx="8.500" ry="11" fill="currentColor"/><path d="M-6.500-5h13M0-5v17" stroke="#000" stroke-width="2"/>)svg"
              R"svg(<path d="M-3-8.200v.1M3-8.200v.1" stroke="#000" stroke-width="3"/>)svg");
        actor(box, now.bug[i], detection(BUG[i], "currentColor"));
        out << "</g>";
    }

    // me: two half discs that open and close, like my avatar
    const array<int, 4> TURN = {180, 270, 90, 0};
    film.path("me", [](const Game& g) { return g.me; }, 1);
    film.path("box", [](const Game& g) { return g.me; }, 1, 13);
    film.steps("turn", [&](const Game& g) { return format("transform:rotate({}deg)", TURN[g.dir]); });
    actor("me", now.me,
          format(R"svg(<g class="s" style="animation-name:turn;transform:rotate({}deg)" fill="{}"><path class="up" d="M-17 .3a17 17 0 0 1 34 0z"/><path class="lo" d="M-17-.3a17 17 0 0 0 34 0z"/></g>)svg",
                 TURN[now.dir], YELLOW));
    actor("box", now.me, detection("timur", GREEN));

    // the score, which really is c++
    vector<int> scores;
    for (auto& f : frames)
        if (scores.empty() || scores.back() != f.c) scores.push_back(f.c);
    const int base = HEIGHT - 20;
    out << text(LEFT + 4, base, .9, "c =", CREAM, 2.4) << format(R"svg(<g clip-path="url(#hud)"><g class="s" style="animation-name:score;transform:translateY({}px)">)svg", -40 * int(scores.size() - 1));
    for (size_t i = 0; i < scores.size(); i++) out << text(LEFT + 72, base + 40.0 * i, .9, to_string(scores[i]), YELLOW, 2.4);
    out << "</g></g>";
    film.css += "@keyframes score{";
    for (size_t i = 0, row = 0; i < frames.size(); i++) {
        if (i && frames[i].c != frames[i - 1].c) row++;
        if (!i || frames[i].c != frames[i - 1].c) film.css += format("{:.2f}%{{transform:translateY({}px)}}", film.at(i), -40 * int(row));
    }
    film.css += format("to{{transform:translateY({}px)}}}}", -40 * int(scores.size() - 1));

    string middle = format("best {}   level {}", now.best, now.level);
    out << text(WIDTH / 2.0 - hershey(middle).width * .45, base, .9, middle, "#8A8A99", 2.2);
    auto right = [&](const string& s, const string& colour) { return text(WIDTH - LEFT - 4 - hershey(s).width * .9, base, .9, s, colour, 2.4); };
    out << R"svg(<g class="s" style="animation-name:wait"><g class="blink">)svg" << right("your move", CREAM) << "</g></g>";
    out << R"svg(<g class="s" style="animation-name:replay;opacity:0">)svg" << right("replay", "#8A8A99") << "</g>";
    film.css += format("@keyframes replay{{0%{{opacity:1}}{:.2f}%,to{{opacity:0}}}}", film.at(frames.size() - 1));

    string style = format(".a,.s{{animation:{:.2f}s linear infinite}}.s{{animation-timing-function:step-end}}", film.total) +
                   ".up{animation:up .3s ease-in-out infinite alternate}.lo{animation:lo .3s ease-in-out infinite alternate}"
                   ".up{transform:rotate(-28deg)}.lo{transform:rotate(28deg)}@keyframes up{from{transform:rotate(-3deg)}to{transform:rotate(-38deg)}}"
                   "@keyframes lo{from{transform:rotate(3deg)}to{transform:rotate(38deg)}}"
                   ".legs{animation:legs .16s linear infinite alternate}@keyframes legs{from{transform:translateY(-1.5px)}to{transform:translateY(1.5px)}}"
                   ".blink{animation:blink .7s ease-in-out infinite alternate}@keyframes blink{to{opacity:.25}}" +
                   film.css + "@media(prefers-reduced-motion:reduce){*{animation:none!important}}";

    return format(R"svg(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {} {}" fill="none" stroke-linecap="round" stroke-linejoin="round">)svg", WIDTH, HEIGHT) +
           format(R"svg(<style>{}</style><clipPath id="hud"><path d="M0 {}h{}v40H0z"/></clipPath>)svg", style, base - 28, WIDTH) +
           format(R"svg(<rect width="{}" height="{}" rx="14" fill="#000"/>)svg", WIDTH, HEIGHT) + out.str() + "</svg>\n";
}

string keycap(int d) {
    const Text t = hershey(WAY[d]);
    const double w = t.width * .8 + 62;
    const array<string, 4> arrow = {"M30 24H14m7-7-7 7 7 7", "M22 32V16m-7 7 7-7 7 7", "M22 16v16m-7-7 7 7 7-7", "M14 24h16m-7-7 7 7-7 7"};
    return format(R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="{0:.0f}" height="52" viewBox="0 0 {0:.0f} 52" fill="none" stroke-linecap="round" stroke-linejoin="round">)svg", w) +
           format(R"svg(<rect width="{0:.0f}" height="52" rx="10" fill="#B38F00"/><rect width="{0:.0f}" height="47" rx="10" fill="{1}"/>)svg", w, YELLOW) +
           format(R"svg(<path d="{}" stroke="#000" stroke-width="4"/>)svg", arrow[d]) + text(42, 31.5, .8, WAY[d], "#000", 2.8) + "</svg>\n";
}

// ---------------------------------------------------------------- the README

string player(const string& who) { return who.find('.') == string::npos ? format(R"svg(<a href="https://github.com/{0}">@{0}</a>)svg", who) : format("<a href=\"{0}\">{0}</a>", who); }

void publish(const Save& s) {
    vector<Game> film = {s.from};
    Game g = s.from;
    for (auto& [dir, who] : s.moves) play(g, dirOf(dir), film);

    // A new file name for every move, because GitHub caches images for a few minutes. The previous one stays for open tabs.
    const string file = format("maze/board-{}.svg", g.moves);
    spit(file, board(film));
    for (auto& e : fs::directory_iterator("maze")) {
        string name = e.path().filename().string();
        if (name.starts_with("board-") && stoi(name.substr(6)) != g.moves && stoi(name.substr(6)) != g.moves - 1) fs::remove(e.path());
    }

    string html = format("<!-- maze:start (written by me.cpp) -->\n<img src=\"{}\" width=\"100%\" alt=\"A Pac-Man maze whose walls spell TIMUR, drawn as if an "
                         "object detector were watching it. Pac-Man is labelled timur, two bugs chase him, and five of my projects are pickups.\">\n\n<p align=\"center\">\n", file);
    for (int d = 0; d < 4; d++) {
        spit("maze/keys/" + WAY[d] + ".svg", keycap(d));
        if (isOpen(next(g.me, d)))
            html += format("<a href=\"https://github.com/madomilov/madomilov/issues/new?title=move%3A+{0}&body=Press+Create+and+the+maze+does+the+rest.\">"
                           "<img src=\"maze/keys/{0}.svg\" height=\"44\" alt=\"Move {0}\"></a>\n", WAY[d]);
    }
    html += "</p>\n\n<p align=\"center\">Pick a direction, press Create on the issue it opens, and come back in a minute.";
    if (!s.moves.empty()) html += format("<br>Last move: {}, by {}.", s.moves.back().first, player(s.moves.back().second));
    if (s.bestBy != "-") html += format(" Best score: {}, by {}.", g.best, player(s.bestBy));
    html += "</p>\n<!-- maze:end -->";

    string readme = slurp("README.md");
    size_t a = readme.find("<!-- maze:start"), b = readme.find("<!-- maze:end -->");
    if (a == string::npos || b == string::npos) throw runtime_error("README.md has lost its maze comments");
    spit("README.md", readme.substr(0, a) + html + readme.substr(b + 17));
}

// ----------------------------------------------------------------

int main(int argc, char** argv) try {
    const vector<string> arg(argv + 1, argv + argc);
    Save save;
    if (arg.empty()) throw runtime_error("usage: me move <left|up|down|right> <player> | draw | new");
    if (arg[0] != "new") {
        ifstream f("maze/state.txt");
        if (!f) throw runtime_error("no maze/state.txt here, run ./me new first");
        f >> save;
    }

    if (arg[0] == "move" && arg.size() == 3) {
        const int dir = dirOf(arg[1]);
        if (dir < 0 || arg[2].find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.") != string::npos)
            throw runtime_error("not a move");

        vector<Game> film;
        Game g = save.from;
        for (auto& [d, who] : save.moves) play(g, dirOf(d), film);
        const int best = g.best;
        Result r = play(g, dir, film);
        if (r.end == End::wall) {
            cout << "That way is a wall now. Somebody probably moved first, so pick again from the README.\n";
            return 0;
        }
        save.moves.push_back({arg[1], arg[2]});
        if (g.best > best) save.bestBy = arg[2];
        if (save.moves.size() > REPLAY) {
            play(save.from, dirOf(save.moves.front().first), film);
            save.moves.erase(save.moves.begin());
        }

        cout << "Went " << arg[1] << " and ate " << r.ate << ".";
        for (auto& p : r.projects) cout << " Picked up the " << p << ", so the bugs are scared for a few moves.";
        for (auto& b : r.squashed) cout << " Squashed " << b << ".";
        if (r.end == End::crashed) cout << " Then " << r.killer << " got him. c = 0 again.";
        else if (r.end == End::cleared) cout << " That was the last one! Welcome to level " << g.level << ", c = " << g.c << ".";
        else cout << " c = " << g.c << ".";
        cout << " The board in the README is up to date.\n";
    } else if (arg[0] != "draw" && arg[0] != "new") {
        throw runtime_error("usage: me move <left|up|down|right> <player> | draw | new");
    }

    ostringstream state;
    state << save;
    spit("maze/state.txt", state.str());
    publish(save);
} catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
}
