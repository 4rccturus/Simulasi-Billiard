#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>
#include <cstdlib>
#include <ctime>

const float PI = 3.14159265f;
const sf::Color GOLD(218, 197, 132);
const sf::Color BG(0, 43, 25);
const sf::Color GREEN(0, 101, 52);

const float BALL_RADIUS = 20.f;
const float LEFT_BOUND = 334.f;
const float RIGHT_BOUND = 1204.f;
const float TOP_BOUND = 282.f;
const float BOTTOM_BOUND = 676.f;

const float MAX_POWER = 1450.f;
const float BASE_POWER = 350.f;
const float CHARGE_RATE = 950.f;

// Fungsi dasar vektor (kompatibel C++98/C++11/Dev-C++)
float clampFloat(float v, float lo, float hi) {
    return std::max(lo, std::min(v, hi));
}

float length(sf::Vector2f v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

sf::Vector2f normalize(sf::Vector2f v) {
    float l = length(v);
    if (l == 0.f) return sf::Vector2f(0.f, 0.f);
    return sf::Vector2f(v.x / l, v.y / l);
}

float dot(sf::Vector2f a, sf::Vector2f b) {
    return a.x * b.x + a.y * b.y;
}

bool pointInRect(sf::Vector2f p, float x, float y, float w, float h) {
    return (p.x >= x && p.x <= x + w && p.y >= y && p.y <= y + h);
}

std::string intToString(int value) {
    if (value == 0) return "0";
    bool neg = value < 0;
    unsigned int u = neg ? static_cast<unsigned int>(-value) : static_cast<unsigned int>(value);
    std::string res;
    while (u > 0) {
        res.push_back(static_cast<char>('0' + (u % 10)));
        u /= 10;
    }
    if (neg) res.push_back('-');
    std::reverse(res.begin(), res.end());
    return res;
}

void drawLine(
    sf::RenderTarget& w,
    sf::Vector2f a,
    sf::Vector2f b,
    float thickness,
    sf::Color color
) {
    sf::Vector2f d = b - a;
    float len = length(d);
    if (len <= 0.f) return;
    sf::RectangleShape line(sf::Vector2f(len, thickness));
    line.setOrigin(0.f, thickness / 2.f);
    line.setPosition(a);
    line.setRotation(std::atan2(d.y, d.x) * 180.f / PI);
    line.setFillColor(color);
    w.draw(line);
}

void roundedRect(
    sf::RenderTarget& target,
    float x, float y, float w, float h,
    float r,
    sf::Color fill,
    sf::Color outline = sf::Color::Transparent,
    float thickness = 0.f
) {
    sf::ConvexShape shape;
    const int N = 12;
    shape.setPointCount(N * 4);
    for (int c = 0; c < 4; c++) {
        float cx = (c == 0 || c == 3) ? (x + r) : (x + w - r);
        float cy = (c == 0 || c == 1) ? (y + r) : (y + h - r);
        float start = -180.f + c * 90.f;
        for (int i = 0; i < N; i++) {
            float angle = (start + i * 90.f / (N - 1)) * PI / 180.f;
            shape.setPoint(c * N + i, sf::Vector2f(
                cx + r * std::cos(angle),
                cy + r * std::sin(angle)
            ));
        }
    }
    shape.setFillColor(fill);
    shape.setOutlineColor(outline);
    shape.setOutlineThickness(thickness);
    target.draw(shape);
}

void drawDottedLine(
    sf::RenderTarget& w,
    sf::Vector2f start,
    sf::Vector2f end,
    float radius,
    float spacing,
    sf::Color color
) {
    sf::Vector2f d = end - start;
    float len = length(d);
    if (len <= 0.f || spacing <= 0.f) return;
    sf::Vector2f direction = normalize(d);
    for (float t = 0.f; t <= len; t += spacing) {
        sf::CircleShape dotShape(radius);
        dotShape.setOrigin(radius, radius);
        dotShape.setPosition(
            start.x + direction.x * t,
            start.y + direction.y * t
        );
        dotShape.setFillColor(color);
        w.draw(dotShape);
    }
}

void drawCenteredText(
    sf::RenderTarget& target,
    const std::string& textStr,
    const sf::Font& font,
    bool fontLoaded,
    float cx,
    float cy,
    unsigned int size,
    sf::Color color,
    bool bold = false
) {
    if (!fontLoaded) return;
    sf::Text t(textStr, font, size);
    if (bold) t.setStyle(sf::Text::Bold);
    t.setFillColor(color);
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    t.setPosition(cx, cy);
    target.draw(t);
}

// Gambar bola biliard bernomor (solid & stripe)
void drawPoolBall(
    sf::RenderTarget& target,
    sf::Vector2f center,
    float radius,
    sf::Color color,
    int number,
    const sf::Font& font,
    bool fontLoaded
) {
    sf::CircleShape ball(radius);
    ball.setOrigin(radius, radius);
    ball.setPosition(center);
    ball.setFillColor(color);
    ball.setOutlineThickness(1.2f);
    ball.setOutlineColor(sf::Color(35, 35, 35, 180));
    target.draw(ball);

    if (number >= 9 && number <= 15) {
        sf::CircleShape whiteBand(radius * 0.92f);
        whiteBand.setOrigin(radius * 0.92f, radius * 0.92f);
        whiteBand.setPosition(center);
        whiteBand.setScale(1.f, 0.43f);
        whiteBand.setFillColor(sf::Color(248, 246, 235));
        target.draw(whiteBand);

        sf::CircleShape colorBand(radius * 0.92f);
        colorBand.setOrigin(radius * 0.92f, radius * 0.92f);
        colorBand.setPosition(center);
        colorBand.setScale(1.f, 0.20f);
        colorBand.setFillColor(color);
        target.draw(colorBand);
    }

    float numberRadius = radius * 0.39f;
    sf::CircleShape numberPatch(numberRadius);
    numberPatch.setOrigin(numberRadius, numberRadius);
    numberPatch.setPosition(center);
    numberPatch.setFillColor(sf::Color(250, 249, 241));
    target.draw(numberPatch);

    if (fontLoaded) {
        sf::Text label(
            intToString(number),
            font,
            static_cast<unsigned int>(std::max(9.f, radius * 0.72f))
        );
        label.setStyle(sf::Text::Bold);
        label.setFillColor(sf::Color(20, 20, 20));
        sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
        label.setPosition(center.x, center.y - 1.f);
        target.draw(label);
    }
}

bool loadSpriteFit(
    sf::Texture& tex,
    sf::Sprite& sprite,
    const std::string& path,
    float x,
    float y,
    float w,
    float h
) {
    if (!tex.loadFromFile(path)) {
        return false;
    }
    tex.setSmooth(true);
    sprite.setTexture(tex, true);
    sf::Vector2u sz = tex.getSize();
    if (sz.x > 0 && sz.y > 0) {
        sprite.setScale(w / static_cast<float>(sz.x), h / static_cast<float>(sz.y));
        sprite.setPosition(x, y);
    }
    return true;
}

bool loadFullScreenAsset(
    sf::Texture& tex,
    sf::Sprite& sprite,
    const std::string& fileName
) {
    if (loadSpriteFit(tex, sprite, fileName, 0.f, 0.f, 1536.f, 864.f)) {
        return true;
    }
    return loadSpriteFit(tex, sprite, "assets/" + fileName, 0.f, 0.f, 1536.f, 864.f);
}

bool loadIconAsset(sf::Texture& tex, const std::string& fileName) {
    if (tex.loadFromFile(fileName)) {
        tex.setSmooth(true);
        return true;
    }
    if (tex.loadFromFile("assets/" + fileName)) {
        tex.setSmooth(true);
        return true;
    }
    return false;
}

void drawCenteredIcon(
    sf::RenderTarget& target,
    const sf::Texture& tex,
    bool loaded,
    float cx,
    float cy,
    float maxBoxSize,
    sf::Color tint = sf::Color::White
) {
    if (!loaded) return;
    sf::Vector2u sz = tex.getSize();
    if (sz.x == 0 || sz.y == 0) return;
    sf::Sprite spr(tex);
    float w = static_cast<float>(sz.x);
    float h = static_cast<float>(sz.y);
    float sc = std::min(maxBoxSize / w, maxBoxSize / h);
    spr.setOrigin(w / 2.f, h / 2.f);
    spr.setScale(sc, sc);
    spr.setPosition(cx, cy);
    spr.setColor(tint);
    target.draw(spr);
}

// Class Player
class Player {
public:
    std::string name;
    int score;
    Player(const std::string& n) : name(n), score(0) {}
};

// Class Ball
class Ball {
public:
    sf::Vector2f pos;
    sf::Vector2f velocity;
    float radius;
    sf::Color color;
    bool active;
    int number;

    Ball(sf::Vector2f p, float r, sf::Color c, int n = 0)
        : pos(p), velocity(0.f, 0.f), radius(r), color(c), active(true), number(n) {}

    void draw(sf::RenderWindow& w, const sf::Font& font, bool fontLoaded) const {
        if (!active) return;

        sf::CircleShape shadow(radius);
        shadow.setOrigin(radius, radius);
        shadow.setPosition(pos.x + 6.f, pos.y + 8.f);
        shadow.setFillColor(sf::Color(0, 0, 0, 65));
        w.draw(shadow);

        if (number <= 0) {
            sf::CircleShape plainBall(radius);
            plainBall.setOrigin(radius, radius);
            plainBall.setPosition(pos);
            plainBall.setFillColor(color);
            plainBall.setOutlineThickness(1.2f);
            plainBall.setOutlineColor(sf::Color(35, 35, 35, 180));
            w.draw(plainBall);
        } else {
            drawPoolBall(w, pos, radius, color, number, font, fontLoaded);
        }

        sf::CircleShape shine(radius * 0.22f);
        shine.setOrigin(radius * 0.22f, radius * 0.22f);
        shine.setPosition(pos.x - radius * 0.34f, pos.y - radius * 0.38f);
        shine.setFillColor(sf::Color(255, 255, 255, 65));
        w.draw(shine);
    }

    void update(float dt) {
        if (!active) return;
        float speed = length(velocity);
        if (speed > 0.5f) {
            const float friction = 190.f;
            float newSpeed = std::max(0.f, speed - friction * dt);
            velocity = velocity * (newSpeed / speed);
            pos += velocity * dt;
        } else {
            velocity = sf::Vector2f(0.f, 0.f);
        }
    }

    bool isMoving() const {
        return active && length(velocity) > 0.5f;
    }

    void stop() {
        velocity = sf::Vector2f(0.f, 0.f);
    }

    void shoot(sf::Vector2f direction, float power) {
        velocity = normalize(direction) * power;
    }
};

// Class Table
class Table {
public:
    void draw(sf::RenderWindow& w) const {
        sf::RectangleShape rail(sf::Vector2f(1038.f, 536.f));
        rail.setPosition(253.f, 212.f);
        rail.setFillColor(sf::Color(155, 88, 43));
        rail.setOutlineThickness(4.f);
        rail.setOutlineColor(sf::Color(83, 43, 24));
        w.draw(rail);

        sf::RectangleShape cloth(sf::Vector2f(918.f, 438.f));
        cloth.setPosition(310.f, 260.f);
        cloth.setFillColor(GREEN);
        w.draw(cloth);

        sf::ConvexShape top;
        top.setPointCount(4);
        top.setPoint(0, sf::Vector2f(310.f, 260.f));
        top.setPoint(1, sf::Vector2f(1228.f, 260.f));
        top.setPoint(2, sf::Vector2f(1205.f, 282.f));
        top.setPoint(3, sf::Vector2f(333.f, 282.f));
        top.setFillColor(sf::Color(0, 76, 39));
        w.draw(top);

        sf::ConvexShape bottom;
        bottom.setPointCount(4);
        bottom.setPoint(0, sf::Vector2f(333.f, 676.f));
        bottom.setPoint(1, sf::Vector2f(1205.f, 676.f));
        bottom.setPoint(2, sf::Vector2f(1228.f, 698.f));
        bottom.setPoint(3, sf::Vector2f(310.f, 698.f));
        bottom.setFillColor(sf::Color(0, 76, 39));
        w.draw(bottom);

        sf::ConvexShape left;
        left.setPointCount(4);
        left.setPoint(0, sf::Vector2f(310.f, 260.f));
        left.setPoint(1, sf::Vector2f(334.f, 282.f));
        left.setPoint(2, sf::Vector2f(334.f, 676.f));
        left.setPoint(3, sf::Vector2f(310.f, 698.f));
        left.setFillColor(sf::Color(0, 78, 41));
        w.draw(left);

        sf::ConvexShape right;
        right.setPointCount(4);
        right.setPoint(0, sf::Vector2f(1228.f, 260.f));
        right.setPoint(1, sf::Vector2f(1204.f, 282.f));
        right.setPoint(2, sf::Vector2f(1204.f, 676.f));
        right.setPoint(3, sf::Vector2f(1228.f, 698.f));
        right.setFillColor(sf::Color(0, 78, 41));
        w.draw(right);

        drawLine(w, sf::Vector2f(334.f, 282.f), sf::Vector2f(1204.f, 282.f), 2.f, sf::Color(0, 62, 31));
        drawLine(w, sf::Vector2f(334.f, 676.f), sf::Vector2f(1204.f, 676.f), 2.f, sf::Color(0, 62, 31));

        float tx[6] = {398.f, 540.f, 682.f, 858.f, 1000.f, 1142.f};
        float bx[6] = {392.f, 534.f, 676.f, 864.f, 1006.f, 1148.f};
        for (int i = 0; i < 6; i++) {
            sf::CircleShape a(5.f), b(5.f);
            a.setPosition(tx[i] - 5.f, 231.f);
            b.setPosition(bx[i] - 5.f, 718.f);
            a.setFillColor(sf::Color(245, 239, 218));
            b.setFillColor(sf::Color(245, 239, 218));
            w.draw(a);
            w.draw(b);
        }

        float sy[3] = {336.f, 479.f, 621.f};
        for (int i = 0; i < 3; i++) {
            sf::CircleShape a(5.f), b(5.f);
            a.setPosition(276.f, sy[i] - 5.f);
            b.setPosition(1255.f, sy[i] - 5.f);
            a.setFillColor(sf::Color(245, 239, 218));
            b.setFillColor(sf::Color(245, 239, 218));
            w.draw(a);
            w.draw(b);
        }

        sf::RectangleShape insertTop(sf::Vector2f(78.f, 48.f));
        insertTop.setPosition(731.f, 212.f);
        insertTop.setFillColor(sf::Color(145, 145, 140));
        w.draw(insertTop);

        sf::RectangleShape insertBottom(sf::Vector2f(78.f, 48.f));
        insertBottom.setPosition(731.f, 698.f);
        insertBottom.setFillColor(sf::Color(145, 145, 140));
        w.draw(insertBottom);

        sf::Vector2f holes[6] = {
            sf::Vector2f(299.f, 255.f), sf::Vector2f(769.f, 260.f), sf::Vector2f(1246.f, 255.f),
            sf::Vector2f(299.f, 704.f), sf::Vector2f(769.f, 698.f), sf::Vector2f(1246.f, 704.f)
        };
        for (int i = 0; i < 6; i++) {
            sf::CircleShape pocket(39.f);
            pocket.setPosition(holes[i].x - 39.f, holes[i].y - 39.f);
            pocket.setFillColor(sf::Color::Black);
            w.draw(pocket);
        }
    }

    bool checkPocket(sf::Vector2f pos) const {
        sf::Vector2f holes[6] = {
            sf::Vector2f(299.f, 255.f), sf::Vector2f(769.f, 260.f), sf::Vector2f(1246.f, 255.f),
            sf::Vector2f(299.f, 704.f), sf::Vector2f(769.f, 698.f), sf::Vector2f(1246.f, 704.f)
        };
        for (int i = 0; i < 6; i++) {
            if (length(pos - holes[i]) < 82.f) {
                return true;
            }
        }
        return false;
    }
};

// Class Score
class Score {
private:
    Player p1, p2;
    std::vector<std::pair<sf::Color, int> > capturedP1;
    std::vector<std::pair<sf::Color, int> > capturedP2;

    void drawPlayer(
        sf::RenderWindow& w,
        const sf::Font& font,
        float x,
        bool left,
        const Player& player,
        bool isTurn,
        const sf::Texture* avatarTex,
        bool avatarLoaded
    ) const {
        sf::Color pc = left ? sf::Color(0, 113, 62) : sf::Color(145, 20, 28);
        sf::Color bgPanel(0, 39, 24);
        const float panelY = 59.f;
        const float panelW = 646.f;
        const float panelH = 86.f;
        const float panelR = 43.f;
        const float outlineThick = isTurn ? 6.f : 2.f;

        roundedRect(
            w, x, panelY, panelW, panelH, panelR,
            bgPanel,
            isTurn ? sf::Color(255, 220, 90) : GOLD,
            outlineThick
        );

        sf::ConvexShape nameBg;
        const int N = 12;
        nameBg.setPointCount(N * 2 + 2);
        float leftBoxW = 242.f;
        float innerR = panelR - 2.f;
        float innerX = x + 2.f;
        float innerY = panelY + 2.f;
        float innerH = panelH - 4.f;
        for (int i = 0; i < N; i++) {
            float angle = (-180.f + i * 90.f / (N - 1)) * PI / 180.f;
            nameBg.setPoint(i, sf::Vector2f(
                innerX + innerR + innerR * std::cos(angle),
                innerY + innerR + innerR * std::sin(angle)
            ));
        }
        nameBg.setPoint(N, sf::Vector2f(innerX + leftBoxW, innerY));
        nameBg.setPoint(N + 1, sf::Vector2f(innerX + leftBoxW, innerY + innerH));
        for (int i = 0; i < N; i++) {
            float angle = (90.f + i * 90.f / (N - 1)) * PI / 180.f;
            nameBg.setPoint(N + 2 + i, sf::Vector2f(
                innerX + innerR + innerR * std::cos(angle),
                innerY + innerH - innerR + innerR * std::sin(angle)
            ));
        }
        nameBg.setFillColor(pc);
        w.draw(nameBg);

        drawLine(
            w,
            sf::Vector2f(innerX + leftBoxW, innerY),
            sf::Vector2f(innerX + leftBoxW, innerY + innerH),
            2.f,
            GOLD
        );

        if (isTurn && font.getInfo().family != "") {
            roundedRect(
                w, x + 93.f, 31.f, 126.f, 25.f, 10.f,
                sf::Color(255, 213, 75),
                sf::Color(255, 245, 180), 1.5f
            );
            sf::Text turnLabel("GILIRAN", font, 15);
            turnLabel.setStyle(sf::Text::Bold);
            turnLabel.setFillColor(sf::Color(35, 35, 20));
            sf::FloatRect turnBounds = turnLabel.getLocalBounds();
            turnLabel.setOrigin(
                turnBounds.left + turnBounds.width / 2.f,
                turnBounds.top + turnBounds.height / 2.f
            );
            turnLabel.setPosition(x + 156.f, 43.f);
            w.draw(turnLabel);
        }

        float avatarCx = x + 52.f;
        float avatarCy = 102.f;
        float avatarBox = (!left && player.name == "Computer") ? 78.f : 46.f;
        if (avatarLoaded && avatarTex != NULL) {
            drawCenteredIcon(w, *avatarTex, true, avatarCx, avatarCy, avatarBox);
        } else {
            sf::CircleShape head(14.f);
            head.setOrigin(14.f, 14.f);
            head.setPosition(avatarCx, avatarCy - 12.f);
            head.setFillColor(sf::Color::White);
            w.draw(head);

            sf::CircleShape body(20.f, 40);
            body.setOrigin(20.f, 20.f);
            body.setScale(1.f, 0.72f);
            body.setPosition(avatarCx, avatarCy + 14.f);
            body.setFillColor(sf::Color::White);
            w.draw(body);
        }

        if (font.getInfo().family != "") {
            unsigned int nameSize = (player.name.length() > 4) ? 28 : 38;
            float nameY = (player.name.length() > 4) ? 70.f : 64.f;
            sf::Text name(player.name, font, nameSize);
            name.setStyle(sf::Text::Bold);
            name.setFillColor(sf::Color::White);
            name.setPosition(x + 92.f, nameY);
            w.draw(name);

            sf::Text scoreText("Skor: " + intToString(player.score), font, 23);
            scoreText.setFillColor(sf::Color::White);
            scoreText.setPosition(x + 92.f, 112.f);
            w.draw(scoreText);
        }

        const std::vector<std::pair<sf::Color, int> >& captured = left ? capturedP1 : capturedP2;
        for (int i = 0; i < 7; i++) {
            float cx = x + 270.f + i * 52.f;
            sf::CircleShape slot(22.f);
            slot.setOrigin(22.f, 22.f);
            slot.setPosition(cx, 102.f);
            slot.setFillColor(sf::Color(0, 0, 0));
            slot.setOutlineThickness(1.2f);
            slot.setOutlineColor(sf::Color(90, 80, 70, 180));
            w.draw(slot);

            if (i < static_cast<int>(captured.size())) {
                drawPoolBall(
                    w,
                    sf::Vector2f(cx, 102.f),
                    20.f,
                    captured[i].first,
                    captured[i].second,
                    font,
                    font.getInfo().family != ""
                );
            }
        }
    }

public:
    Score() : p1("P1"), p2("P2") {}

    void setPlayerNames(const std::string& n1, const std::string& n2) {
        p1.name = n1;
        p2.name = n2;
    }

    int getScore(int playerIndex) const {
        return (playerIndex == 0) ? p1.score : p2.score;
    }

    void reset() {
        p1.score = 0;
        p2.score = 0;
        capturedP1.clear();
        capturedP2.clear();
    }

    void addScore(int playerIndex, int points) {
        if (playerIndex == 0) p1.score += points;
        else p2.score += points;
    }

    void addCapturedBall(int playerIndex, sf::Color color, int number) {
        if (playerIndex == 0) capturedP1.push_back(std::make_pair(color, number));
        else capturedP2.push_back(std::make_pair(color, number));
    }

    void draw(
        sf::RenderWindow& w,
        const sf::Font& font,
        int currentPlayer,
        const sf::Texture* p1AvatarTex = NULL,
        bool p1AvatarLoaded = false,
        const sf::Texture* p2AvatarTex = NULL,
        bool p2AvatarLoaded = false
    ) const {
        drawPlayer(w, font, 49.f, true, p1, currentPlayer == 0, p1AvatarTex, p1AvatarLoaded);
        drawPlayer(w, font, 816.f, false, p2, currentPlayer == 1, p2AvatarTex, p2AvatarLoaded);

        if (font.getInfo().family != "") {
            sf::Text vs("VS", font, 38);
            vs.setStyle(sf::Text::Bold);
            vs.setFillColor(sf::Color(220, 190, 100));
            vs.setPosition(728.f, 78.f);
            w.draw(vs);
        }
    }
};

// Class TurnManager
class TurnManager {
private:
    int currentPlayerIndex;
public:
    TurnManager() : currentPlayerIndex(0) {}
    int getCurrentPlayer() const { return currentPlayerIndex; }
    void switchTurn() { currentPlayerIndex = (currentPlayerIndex + 1) % 2; }
    void resetTurn() { currentPlayerIndex = 0; }
};

// Class Cue
class Cue {
public:
    void draw(
        sf::RenderWindow& w,
        sf::Vector2f ballPosition,
        sf::Vector2f direction,
        float pullBack,
        float hitOffset = 0.f
    ) const {
        direction = normalize(direction);
        if (length(direction) == 0.f) return;
        float offset = pullBack - hitOffset;
        sf::Vector2f start = ballPosition - direction * (35.f + offset);
        const float cueLength = 600.f;
        sf::Vector2f end = start - direction * cueLength;
        drawLine(w, start, end, 13.f, sf::Color(222, 194, 151));

        sf::Vector2f gripEnd = end;
        sf::Vector2f gripStart = start - direction * 420.f;
        drawLine(w, gripStart, gripEnd, 14.f, sf::Color(15, 45, 68));
    }
};

// Class Menu
class Menu {
private:
    sf::Texture texBegron, texModeBg, texSinglePlayerIcon, texMultiPlayerIcon, texExitIcon;
    sf::Sprite spriteBegron, spriteModeBg;
    bool begronLoaded, modeBgLoaded, singlePlayerIconLoaded, multiPlayerIconLoaded, exitIconLoaded;

public:
    Menu()
        : begronLoaded(false), modeBgLoaded(false),
          singlePlayerIconLoaded(false), multiPlayerIconLoaded(false), exitIconLoaded(false) {}

    void loadAssets() {
        begronLoaded = loadFullScreenAsset(texBegron, spriteBegron, "begron.png");
        modeBgLoaded = loadFullScreenAsset(texModeBg, spriteModeBg, "mode.png");
        singlePlayerIconLoaded = loadIconAsset(texSinglePlayerIcon, "single_player.png");
        multiPlayerIconLoaded = loadIconAsset(texMultiPlayerIcon, "multi_player.png");
        if (!multiPlayerIconLoaded) {
            multiPlayerIconLoaded = singlePlayerIconLoaded;
            if (singlePlayerIconLoaded) texMultiPlayerIcon = texSinglePlayerIcon;
        }
        exitIconLoaded = loadIconAsset(texExitIcon, "exit.png");
    }

    bool isHoverHomeMain(sf::Vector2f mouse) const {
        return pointInRect(mouse, 578.f, 491.f, 380.f, 72.f);
    }

    bool isHoverHomeExit(sf::Vector2f mouse) const {
        return pointInRect(mouse, 578.f, 593.f, 380.f, 72.f);
    }

    bool isHoverSingleMode(sf::Vector2f mouse) const {
        return pointInRect(mouse, 196.f, 305.f, 522.f, 396.f);
    }

    bool isHoverMultiMode(sf::Vector2f mouse) const {
        return pointInRect(mouse, 835.f, 305.f, 522.f, 396.f);
    }

    void renderHomeScreen(sf::RenderWindow& window, const sf::Font& font,
                          bool fontLoaded, sf::Vector2f mouse) const {
        window.clear(sf::Color(12, 46, 26));
        if (begronLoaded) window.draw(spriteBegron);

        bool hoverMain = isHoverHomeMain(mouse);
        roundedRect(window, 578.f, 491.f, 380.f, 72.f, 36.f,
            hoverMain ? sf::Color(14, 78, 44) : sf::Color(6, 44, 25),
            hoverMain ? sf::Color(255, 226, 110) : GOLD, hoverMain ? 4.f : 3.f);

        sf::ConvexShape playTri;
        playTri.setPointCount(3);
        playTri.setPoint(0, sf::Vector2f(668.f, 511.f));
        playTri.setPoint(1, sf::Vector2f(668.f, 543.f));
        playTri.setPoint(2, sf::Vector2f(698.f, 527.f));
        playTri.setFillColor(sf::Color::White);
        window.draw(playTri);
        drawCenteredText(window, "Main", font, fontLoaded, 795.f, 527.f, 36, sf::Color::White, true);

        bool hoverExit = isHoverHomeExit(mouse);
        roundedRect(window, 578.f, 593.f, 380.f, 72.f, 36.f,
            hoverExit ? sf::Color(14, 78, 44) : sf::Color(6, 44, 25),
            hoverExit ? sf::Color(255, 226, 110) : GOLD, hoverExit ? 4.f : 3.f);

        if (exitIconLoaded) {
            drawCenteredIcon(window, texExitIcon, true, 678.f, 629.f, 68.f);
        } else {
            sf::RectangleShape doorBox(sf::Vector2f(24.f, 28.f));
            doorBox.setPosition(658.f, 615.f);
            doorBox.setFillColor(sf::Color::Transparent);
            doorBox.setOutlineThickness(3.f);
            doorBox.setOutlineColor(sf::Color::White);
            window.draw(doorBox);
            drawLine(window, sf::Vector2f(672.f, 629.f), sf::Vector2f(696.f, 629.f), 3.f, sf::Color::White);
            drawLine(window, sf::Vector2f(688.f, 621.f), sf::Vector2f(696.f, 629.f), 3.f, sf::Color::White);
            drawLine(window, sf::Vector2f(688.f, 637.f), sf::Vector2f(696.f, 629.f), 3.f, sf::Color::White);
        }
        drawCenteredText(window, "Keluar", font, fontLoaded, 795.f, 629.f, 36, sf::Color::White, true);
    }

    void renderModeScreen(sf::RenderWindow& window, const sf::Font& font,
                          bool fontLoaded, sf::Vector2f mouse) const {
        window.clear(sf::Color(12, 46, 26));
        if (modeBgLoaded) window.draw(spriteModeBg);

        bool hoverSingle = isHoverSingleMode(mouse);
        roundedRect(window, 196.f, 305.f, 522.f, 396.f, 38.f,
            hoverSingle ? sf::Color(12, 68, 38) : sf::Color(4, 34, 19),
            hoverSingle ? sf::Color(255, 228, 115) : GOLD, hoverSingle ? 5.f : 3.f);
        if (singlePlayerIconLoaded) {
            drawCenteredIcon(window, texSinglePlayerIcon, true, 457.f, 408.f, 175.f);
        }
        drawCenteredText(window, "Single Player", font, fontLoaded, 457.f, 558.f, 48, sf::Color::White, true);
        drawCenteredText(window, "(Bermain melawan computer)", font, fontLoaded, 457.f, 622.f, 26, sf::Color(225, 232, 228), false);

        bool hoverMulti = isHoverMultiMode(mouse);
        roundedRect(window, 835.f, 305.f, 522.f, 396.f, 38.f,
            hoverMulti ? sf::Color(12, 68, 38) : sf::Color(4, 34, 19),
            hoverMulti ? sf::Color(255, 228, 115) : GOLD, hoverMulti ? 5.f : 3.f);
        if (multiPlayerIconLoaded) {
            drawCenteredIcon(window, texMultiPlayerIcon, true, 1096.f, 412.f, 225.f);
        }
        drawCenteredText(window, "Multi Player", font, fontLoaded, 1096.f, 558.f, 48, sf::Color::White, true);
        drawCenteredText(window, "(Bermain dengan teman)", font, fontLoaded, 1096.f, 622.f, 26, sf::Color(225, 232, 228), false);
    }
};

// Class Game
class Game {
private:
    enum ScreenState {
        SCREEN_HOME = 0,
        SCREEN_MODE = 1,
        SCREEN_PLAY = 2,
        SCREEN_SETTINGS = 3,
        SCREEN_RESULT = 4
    };

    enum GameMode {
        MODE_SINGLE = 0,
        MODE_MULTI = 1
    };

    sf::RenderWindow window;
    sf::Font font;
    sf::Font titleFont;
    bool fontLoaded;
    bool titleFontLoaded;

    // ===== AUDIO: BACKSOUND & EFEK SUARA =====
    sf::Music bgmMusic;
    bool bgmLoaded;
    bool waitingForBgmLoop;
    sf::Clock bgmLoopClock;

    sf::SoundBuffer clickBuffer;
    sf::Sound clickSound;
    bool clickSfxLoaded;

    sf::SoundBuffer ballSoloBuffer;
    sf::Sound ballSoloSound;
    bool ballSoloLoaded;
    sf::Clock soloSfxCooldownClock;
    bool soloSfxHasPlayedBefore;

    sf::SoundBuffer ballMultiBuffer;
    sf::Sound ballMultiSound;
    bool ballMultiLoaded;
    sf::Clock multiSfxCooldownClock;
    bool multiSfxHasPlayedBefore;

    sf::SoundBuffer holeBuffer;
    sf::Sound holeSound;
    bool holeSfxLoaded;
    sf::Clock holeSfxCooldownClock;
    bool holeSfxHasPlayedBefore;

    // Sound menang & kalah
    sf::SoundBuffer menangBuffer;
    sf::Sound menangSound;
    bool menangSfxLoaded;

    sf::SoundBuffer kalahBuffer;
    sf::Sound kalahSound;
    bool kalahSfxLoaded;

    sf::Texture texPengaturanBg;
    sf::Sprite spritePengaturanBg;
    bool pengaturanBgLoaded;

    sf::Texture texKalahKomputerBg;
    sf::Sprite spriteKalahKomputerBg;
    bool kalahKomputerBgLoaded;

    sf::Texture texMenangKomputerBg;
    sf::Sprite spriteMenangKomputerBg;
    bool menangKomputerBgLoaded;

    sf::Texture texMenangMultiBg;
    sf::Sprite spriteMenangMultiBg;
    bool menangMultiBgLoaded;

    sf::Texture texMusikIcon;
    sf::Texture texVoiceIcon;
    sf::Texture texPlayIcon;
    sf::Texture texRestartIcon;
    sf::Texture texHomeIcon;
    sf::Texture texExitIcon;
    sf::Texture texSettingIcon;
    sf::Texture texPcIcon;
    sf::Texture texSinglePlayerIcon;
    sf::Texture texMultiPlayerIcon;

    bool musikIconLoaded;
    bool voiceIconLoaded;
    bool playIconLoaded;
    bool restartIconLoaded;
    bool homeIconLoaded;
    bool exitIconLoaded;
    bool settingIconLoaded;
    bool pcIconLoaded;
    bool singlePlayerIconLoaded;
    bool multiPlayerIconLoaded;

    Menu menu;
    Table table;
    Score score;
    Cue cue;
    TurnManager turnManager;
    Ball cueBall;
    std::vector<Ball> targetBalls;

    ScreenState screenState;
    ScreenState previousScreenState;
    GameMode gameMode;

    bool isPaused;
    bool resumePauseOnBack;
    bool musicEnabled;
    bool sfxEnabled;
    float musicVolume;
    float sfxVolume;
    float savedMusicVolume;
    float savedSfxVolume;
    int draggingSlider;

    sf::Clock frameClock;
    sf::Clock powerClock;
    sf::Clock aiThinkClock;
    sf::Clock resultDelayClock;

    bool aiWaitingToShoot;
    float aiThinkDelay;

    sf::Vector2f aimDirection;
    sf::Vector2f mousePosition;
    bool charging;
    bool shotInProgress;
    float power;
    float chargePower;
    float cueHitAnim;
    float lastPowerRatio;

    enum BallGroup { GROUP_OPEN = 0, GROUP_SOLID = 1, GROUP_STRIPE = 2 };
    int playerGroup[2];

    bool gameOver;
    int winnerIndex;
    bool resultTransitionPending;

    bool ballInHand;
    bool foulThisShot;
    bool cueBallPocketed;
    bool railContactThisShot;
    int firstHitNumber;
    int ownBallsAtShotStart;
    int stepCollisions;
    int shotCollisions;
    std::vector<int> pocketedThisShot;
    std::string gameMessage;

    bool tryOpenMusic(const std::string& fileName) {
        if (bgmMusic.openFromFile(fileName)) return true;
        return bgmMusic.openFromFile("assets/" + fileName);
    }

    bool tryLoadSoundBuffer(sf::SoundBuffer& buf, const std::string& fileName) {
        if (buf.loadFromFile(fileName)) return true;
        return buf.loadFromFile("assets/" + fileName);
    }

    void applyAudioVolumes() {
        float effMusic = (musicEnabled && musicVolume > 0.01f) ? clampFloat(musicVolume, 0.f, 1.f) : 0.f;
        float effSfx = (sfxEnabled && sfxVolume > 0.01f) ? clampFloat(sfxVolume, 0.f, 1.f) : 0.f;

        if (bgmLoaded) {
            bool sfxPlaying = (clickSfxLoaded && clickSound.getStatus() == sf::Sound::Playing) ||
                              (ballSoloLoaded && ballSoloSound.getStatus() == sf::Sound::Playing) ||
                              (ballMultiLoaded && ballMultiSound.getStatus() == sf::Sound::Playing) ||
                              (holeSfxLoaded && holeSound.getStatus() == sf::Sound::Playing) ||
                              (menangSfxLoaded && menangSound.getStatus() == sf::Sound::Playing) ||
                              (kalahSfxLoaded && kalahSound.getStatus() == sf::Sound::Playing);
            float duckFactor = sfxPlaying ? 0.72f : 1.0f;
            bgmMusic.setVolume(effMusic * 100.f * duckFactor);
        }

        if (clickSfxLoaded) clickSound.setVolume(effSfx * 100.f);
        if (ballSoloLoaded) ballSoloSound.setVolume(effSfx * 100.f);
        if (ballMultiLoaded) ballMultiSound.setVolume(effSfx * 100.f);
        if (holeSfxLoaded) holeSound.setVolume(effSfx * 100.f);
        if (menangSfxLoaded) menangSound.setVolume(effSfx * 100.f);
        if (kalahSfxLoaded) kalahSound.setVolume(effSfx * 100.f);
    }

    void loadAudioAssets() {
        bgmMusic.setLoop(false);
        bgmLoaded = tryOpenMusic("bgm.ogg");
        waitingForBgmLoop = false;
        if (bgmLoaded && musicEnabled && musicVolume > 0.01f) {
            applyAudioVolumes();
            bgmMusic.play();
        }

        clickSfxLoaded = tryLoadSoundBuffer(clickBuffer, "click.ogg") ||
                         tryLoadSoundBuffer(clickBuffer, "click.wav") ||
                         tryLoadSoundBuffer(clickBuffer, "click.mp3");
        if (clickSfxLoaded) {
            clickSound.setBuffer(clickBuffer);
            clickSound.setLoop(false);
        }

        ballSoloLoaded = tryLoadSoundBuffer(ballSoloBuffer, "ballSolo.ogg");
        if (ballSoloLoaded) {
            ballSoloSound.setBuffer(ballSoloBuffer);
            ballSoloSound.setLoop(false);
        }

        ballMultiLoaded = tryLoadSoundBuffer(ballMultiBuffer, "ballMulti.ogg");
        if (ballMultiLoaded) {
            ballMultiSound.setBuffer(ballMultiBuffer);
            ballMultiSound.setLoop(false);
        }

        holeSfxLoaded = tryLoadSoundBuffer(holeBuffer, "hole.ogg");
        if (holeSfxLoaded) {
            holeSound.setBuffer(holeBuffer);
            holeSound.setLoop(false);
        }

        menangSfxLoaded = tryLoadSoundBuffer(menangBuffer, "menang.ogg");
        if (menangSfxLoaded) {
            menangSound.setBuffer(menangBuffer);
            menangSound.setLoop(false);
        }

        kalahSfxLoaded = tryLoadSoundBuffer(kalahBuffer, "kalah.ogg");
        if (kalahSfxLoaded) {
            kalahSound.setBuffer(kalahBuffer);
            kalahSound.setLoop(false);
        }

        applyAudioVolumes();
    }

    void playClickSfx() {
        if (!clickSfxLoaded || !sfxEnabled || sfxVolume <= 0.01f) return;
        clickSound.setVolume(clampFloat(sfxVolume, 0.f, 1.f) * 100.f);
        clickSound.stop();
        clickSound.play();
    }

    void playBallSoloSfx() {
        if (!ballSoloLoaded || !sfxEnabled || sfxVolume <= 0.01f) return;
        if (soloSfxHasPlayedBefore && soloSfxCooldownClock.getElapsedTime().asSeconds() < 0.08f) {
            return;
        }
        soloSfxHasPlayedBefore = true;
        soloSfxCooldownClock.restart();
        ballSoloSound.setVolume(clampFloat(sfxVolume, 0.f, 1.f) * 100.f);
        ballSoloSound.stop();
        ballSoloSound.play();
    }

    void playBallMultiSfx() {
        if (!ballMultiLoaded || !sfxEnabled || sfxVolume <= 0.01f) return;
        if (multiSfxHasPlayedBefore && multiSfxCooldownClock.getElapsedTime().asSeconds() < 0.10f) {
            return;
        }
        multiSfxHasPlayedBefore = true;
        multiSfxCooldownClock.restart();
        ballMultiSound.setVolume(clampFloat(sfxVolume, 0.f, 1.f) * 100.f);
        ballMultiSound.stop();
        ballMultiSound.play();
    }

    void playHoleSfx() {
        if (!holeSfxLoaded || !sfxEnabled || sfxVolume <= 0.01f) return;
        if (holeSfxHasPlayedBefore && holeSfxCooldownClock.getElapsedTime().asSeconds() < 0.07f) {
            return;
        }
        holeSfxHasPlayedBefore = true;
        holeSfxCooldownClock.restart();
        holeSound.setVolume(clampFloat(sfxVolume, 0.f, 1.f) * 100.f);
        holeSound.stop();
        holeSound.play();
    }

    void playMenangSfx() {
        if (!menangSfxLoaded || !sfxEnabled || sfxVolume <= 0.01f) return;
        menangSound.setVolume(clampFloat(sfxVolume, 0.f, 1.f) * 100.f);
        menangSound.stop();
        menangSound.play();
    }

    void playKalahSfx() {
        if (!kalahSfxLoaded || !sfxEnabled || sfxVolume <= 0.01f) return;
        kalahSound.setVolume(clampFloat(sfxVolume, 0.f, 1.f) * 100.f);
        kalahSound.stop();
        kalahSound.play();
    }

    void stopEndMatchSfx() {
        if (menangSfxLoaded && menangSound.getStatus() == sf::Sound::Playing) {
            menangSound.stop();
        }
        if (kalahSfxLoaded && kalahSound.getStatus() == sf::Sound::Playing) {
            kalahSound.stop();
        }
    }

    void playMatchEndSfx(int winner) {
        stopEndMatchSfx();
        if (gameMode == MODE_MULTI) {
            playMenangSfx();
        } else {
            if (winner == 0) {
                playMenangSfx();
            } else {
                playKalahSfx();
            }
        }
    }

    void updateMusicLoop() {
        if (!bgmLoaded) return;
        bool shouldPlay = musicEnabled && (musicVolume > 0.01f);
        if (!shouldPlay) {
            waitingForBgmLoop = false;
            if (bgmMusic.getStatus() != sf::SoundSource::Stopped) {
                bgmMusic.stop();
            }
            applyAudioVolumes();
            return;
        }

        sf::SoundSource::Status st = bgmMusic.getStatus();
        if (st == sf::SoundSource::Stopped) {
            if (!waitingForBgmLoop) {
                waitingForBgmLoop = true;
                bgmLoopClock.restart();
            } else if (bgmLoopClock.getElapsedTime().asSeconds() >= 1.0f) {
                waitingForBgmLoop = false;
                applyAudioVolumes();
                bgmMusic.play();
            }
        } else {
            waitingForBgmLoop = false;
            applyAudioVolumes();
        }
    }

    void loadAssets() {
        fontLoaded = font.loadFromFile("C:/Windows/Fonts/arial.ttf");
        if (!fontLoaded) {
            fontLoaded = font.loadFromFile("arial.ttf");
        }

        titleFontLoaded = titleFont.loadFromFile("C:/Windows/Fonts/georgiab.ttf");
        if (!titleFontLoaded) {
            titleFontLoaded = titleFont.loadFromFile("C:/Windows/Fonts/timesbd.ttf");
        }
        if (!titleFontLoaded && fontLoaded) {
            titleFont = font;
            titleFontLoaded = true;
        }

        pengaturanBgLoaded = loadFullScreenAsset(texPengaturanBg, spritePengaturanBg, "bgPengaturan.png");
        kalahKomputerBgLoaded = loadFullScreenAsset(texKalahKomputerBg, spriteKalahKomputerBg, "kalahDariKomputer.png");
        menangKomputerBgLoaded = loadFullScreenAsset(texMenangKomputerBg, spriteMenangKomputerBg, "menangDariKomputer.png");
        menangMultiBgLoaded = loadFullScreenAsset(texMenangMultiBg, spriteMenangMultiBg, "menangMultiplayer.png");

        musikIconLoaded = loadIconAsset(texMusikIcon, "musik.png");
        voiceIconLoaded = loadIconAsset(texVoiceIcon, "voice.png");
        playIconLoaded = loadIconAsset(texPlayIcon, "play.png");
        restartIconLoaded = loadIconAsset(texRestartIcon, "restart.png");
        homeIconLoaded = loadIconAsset(texHomeIcon, "home.png");
        exitIconLoaded = loadIconAsset(texExitIcon, "exit.png");
        settingIconLoaded = loadIconAsset(texSettingIcon, "setting.png");
        pcIconLoaded = loadIconAsset(texPcIcon, "pc.png");
        singlePlayerIconLoaded = loadIconAsset(texSinglePlayerIcon, "single_player.png");
        multiPlayerIconLoaded = loadIconAsset(texMultiPlayerIcon, "multi_player.png");
        if (!multiPlayerIconLoaded) {
            multiPlayerIconLoaded = singlePlayerIconLoaded;
            if (singlePlayerIconLoaded) texMultiPlayerIcon = texSinglePlayerIcon;
        }

        menu.loadAssets();
        loadAudioAssets();
    }

    void setupBalls() {
        cueBall = Ball(sf::Vector2f(578.f, 518.f), BALL_RADIUS, sf::Color(245, 245, 245), 0);
        targetBalls.clear();

        const sf::Color ballColors[15] = {
            sf::Color(244, 190, 20),  // 1 kuning solid
            sf::Color(30, 85, 205),   // 2 biru solid
            sf::Color(205, 25, 38),   // 3 merah solid
            sf::Color(135, 35, 175),  // 4 ungu solid
            sf::Color(240, 125, 20),  // 5 oranye solid
            sf::Color(25, 145, 65),   // 6 hijau solid
            sf::Color(125, 35, 35),   // 7 marun solid
            sf::Color(20, 20, 20),    // 8 hitam
            sf::Color(244, 190, 20),  // 9 kuning stripe
            sf::Color(30, 85, 205),   // 10 biru stripe
            sf::Color(205, 25, 38),   // 11 merah stripe
            sf::Color(135, 35, 175),  // 12 ungu stripe
            sf::Color(240, 125, 20),  // 13 oranye stripe
            sf::Color(25, 145, 65),   // 14 hijau stripe
            sf::Color(125, 35, 35)    // 15 marun stripe
        };

        int ballNumber = 1;
        for (int row = 0; row < 5; row++) {
            for (int col = 0; col <= row; col++) {
                float x = 900.f + row * 38.f;
                float y = 480.f + (col - row / 2.f) * 42.f;
                targetBalls.push_back(Ball(
                    sf::Vector2f(x, y),
                    BALL_RADIUS,
                    ballColors[ballNumber - 1],
                    ballNumber
                ));
                ballNumber++;
            }
        }
    }

    void startMatch(GameMode selectedMode) {
        stopEndMatchSfx();
        gameMode = selectedMode;
        screenState = SCREEN_PLAY;
        isPaused = false;
        resumePauseOnBack = false;

        score.reset();
        if (gameMode == MODE_SINGLE) {
            score.setPlayerNames("P1", "Computer");
        } else {
            score.setPlayerNames("P1", "P2");
        }

        turnManager.resetTurn();
        setupBalls();

        charging = false;
        shotInProgress = false;
        power = 0.f;
        chargePower = 0.f;
        cueHitAnim = 0.f;
        lastPowerRatio = 0.f;

        playerGroup[0] = GROUP_OPEN;
        playerGroup[1] = GROUP_OPEN;

        gameOver = false;
        winnerIndex = -1;
        resultTransitionPending = false;

        ballInHand = false;
        foulThisShot = false;
        cueBallPocketed = false;
        railContactThisShot = false;
        firstHitNumber = 0;
        ownBallsAtShotStart = 0;
        stepCollisions = 0;
        shotCollisions = 0;
        pocketedThisShot.clear();

        gameMessage = (gameMode == MODE_SINGLE)
            ? "Mode Single Player - Giliran P1"
            : "Mode Multi Player - Giliran P1";

        aiWaitingToShoot = false;
        aiThinkDelay = 0.8f;
        aimDirection = normalize(sf::Vector2f(900.f - cueBall.pos.x, 480.f - cueBall.pos.y));
    }

    void openSettings(ScreenState returnTo, bool keepPausedOnReturn = false) {
        previousScreenState = returnTo;
        resumePauseOnBack = keepPausedOnReturn;
        charging = false;
        power = 0.f;
        draggingSlider = 0;
        screenState = SCREEN_SETTINGS;
    }

    void closeSettings() {
        draggingSlider = 0;
        screenState = previousScreenState;
        if (screenState == SCREEN_PLAY) {
            isPaused = resumePauseOnBack;
        }
    }

    void drawText(const std::string& s, float x, float y, unsigned size, sf::Color color) {
        if (!fontLoaded) return;
        sf::Text t(s, font, size);
        t.setFillColor(color);
        t.setPosition(x, y);
        window.draw(t);
    }

    // ======== HALAMAN 5: SKOR AKHIR (MENANG / KALAH) ========
    void renderResultScreen() {
        window.clear(sf::Color(8, 36, 20));
        bool p1Won = (winnerIndex == 0);
        bool hasCustomBg = false;

        if (gameMode == MODE_SINGLE) {
            if (p1Won && menangKomputerBgLoaded) {
                window.draw(spriteMenangKomputerBg);
                hasCustomBg = true;
            } else if (!p1Won && kalahKomputerBgLoaded) {
                window.draw(spriteKalahKomputerBg);
                hasCustomBg = true;
            }
        } else {
            if (menangMultiBgLoaded) {
                window.draw(spriteMenangMultiBg);
                hasCustomBg = true;
            }
        }

        const float cardW = 426.f;
        const float cardH = 312.f;
        const float leftCardX = 254.f;
        const float rightCardX = 856.f;
        const float cardY = 318.f;
        const float cardR = 46.f;

        if (!hasCustomBg) {
            roundedRect(window, 19.f, 11.f, 1498.f, 842.f, 28.f, sf::Color(8, 42, 23), GOLD, 8.f);
        }

        if (gameMode == MODE_MULTI) {
            bool p1IsWinner = (winnerIndex == 0);
            bool p2IsWinner = (winnerIndex == 1);

            roundedRect(
                window, leftCardX, cardY, cardW, cardH, cardR,
                sf::Color(4, 48, 25),
                p1IsWinner ? sf::Color(255, 224, 92) : sf::Color(135, 130, 105),
                p1IsWinner ? 5.f : 2.5f
            );
            roundedRect(
                window, rightCardX, cardY, cardW, cardH, cardR,
                sf::Color(4, 48, 25),
                p2IsWinner ? sf::Color(255, 224, 92) : sf::Color(135, 130, 105),
                p2IsWinner ? 5.f : 2.5f
            );

            drawCenteredIcon(
                window, texSinglePlayerIcon, singlePlayerIconLoaded,
                leftCardX + cardW / 2.f, 376.f, 52.f,
                p1IsWinner ? sf::Color::White : sf::Color(175, 178, 176)
            );
            drawCenteredText(
                window, "P1", font, fontLoaded,
                leftCardX + cardW / 2.f, 438.f, 30,
                p1IsWinner ? sf::Color::White : sf::Color(175, 178, 176),
                true
            );

            const sf::Texture* p2Icon = multiPlayerIconLoaded ? &texMultiPlayerIcon : &texSinglePlayerIcon;
            bool p2IconOk = multiPlayerIconLoaded || singlePlayerIconLoaded;
            drawCenteredIcon(
                window, *p2Icon, p2IconOk,
                rightCardX + cardW / 2.f, 376.f, 58.f,
                p2IsWinner ? sf::Color::White : sf::Color(175, 178, 176)
            );
            drawCenteredText(
                window, "P2", font, fontLoaded,
                rightCardX + cardW / 2.f, 438.f, 30,
                p2IsWinner ? sf::Color::White : sf::Color(175, 178, 176),
                true
            );

            if (winnerIndex == 0 || winnerIndex == 1) {
                float winCardX = p1IsWinner ? leftCardX : rightCardX;
                float loseCardX = p1IsWinner ? rightCardX : leftCardX;

                roundedRect(
                    window,
                    winCardX - 7.f, cardY - 7.f, cardW + 14.f, cardH + 14.f, cardR + 6.f,
                    sf::Color::Transparent,
                    sf::Color(255, 215, 75, 120),
                    6.f
                );
                roundedRect(
                    window,
                    winCardX, cardY, cardW, cardH, cardR,
                    sf::Color::Transparent,
                    sf::Color(255, 226, 96),
                    6.f
                );

                const float badgeW = 216.f;
                const float badgeH = 38.f;
                const float badgeX = winCardX + (cardW - badgeW) / 2.f;
                const float badgeY = cardY - 22.f;
                roundedRect(
                    window,
                    badgeX, badgeY, badgeW, badgeH, 19.f,
                    sf::Color(246, 202, 74),
                    sf::Color(255, 245, 185),
                    2.5f
                );
                drawCenteredText(
                    window,
                    "PEMENANG",
                    font, fontLoaded,
                    winCardX + cardW / 2.f, badgeY + badgeH / 2.f - 1.f,
                    20,
                    sf::Color(36, 26, 8),
                    true
                );

                roundedRect(
                    window,
                    loseCardX, cardY, cardW, cardH, cardR,
                    sf::Color(0, 0, 0, 75)
                );
            }
        } else if (!hasCustomBg) {
            roundedRect(window, leftCardX, cardY, cardW, cardH, cardR, sf::Color(4, 52, 27), GOLD, 4.f);
            roundedRect(window, rightCardX, cardY, cardW, cardH, cardR, sf::Color(4, 52, 27), GOLD, 4.f);
            drawCenteredIcon(window, texSinglePlayerIcon, singlePlayerIconLoaded, leftCardX + cardW / 2.f, 385.f, 58.f);
            drawCenteredText(window, "P1", font, fontLoaded, leftCardX + cardW / 2.f, 452.f, 32, sf::Color::White, true);
            drawCenteredIcon(window, texPcIcon, pcIconLoaded, rightCardX + cardW / 2.f, 385.f, 84.f);
            drawCenteredText(window, "Komputer", font, fontLoaded, rightCardX + cardW / 2.f, 452.f, 32, sf::Color::White, true);
        }

        int scoreP1 = score.getScore(0);
        int scoreP2 = score.getScore(1);

        drawCenteredText(
            window, "Skor Akhir", font, fontLoaded,
            leftCardX + cardW / 2.f, 502.f, 28, sf::Color::White, true
        );
        drawCenteredText(
            window, intToString(scoreP1), font, fontLoaded,
            leftCardX + cardW / 2.f, 568.f, 54,
            (gameMode == MODE_MULTI && winnerIndex == 0) ? sf::Color(255, 228, 110) : sf::Color::White,
            true
        );

        drawCenteredText(
            window, "Skor Akhir", font, fontLoaded,
            rightCardX + cardW / 2.f, 502.f, 28, sf::Color::White, true
        );
        drawCenteredText(
            window, intToString(scoreP2), font, fontLoaded,
            rightCardX + cardW / 2.f, 568.f, 54,
            (gameMode == MODE_MULTI && winnerIndex == 1) ? sf::Color(255, 228, 110) : sf::Color::White,
            true
        );

        const float btnW = 356.f;
        const float btnH = 88.f;
        const float btnY = 706.f;
        const float btnLeftX = 289.f;
        const float btnRightX = 875.f;
        const float btnR = btnH / 2.f;

        bool hoverReplay = pointInRect(mousePosition, btnLeftX, btnY, btnW, btnH);
        roundedRect(
            window,
            btnLeftX, btnY, btnW, btnH, btnR,
            hoverReplay ? sf::Color(16, 115, 62) : sf::Color(8, 84, 44),
            hoverReplay ? sf::Color(255, 232, 130) : GOLD,
            hoverReplay ? 7.f : 6.f
        );
        if (restartIconLoaded) {
            drawCenteredIcon(window, texRestartIcon, true, btnLeftX + 74.f, btnY + btnH / 2.f, 82.f);
        } else {
            sf::CircleShape ring(18.f, 40);
            ring.setOrigin(18.f, 18.f);
            ring.setPosition(btnLeftX + 74.f, btnY + btnH / 2.f);
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineThickness(4.f);
            ring.setOutlineColor(sf::Color::White);
            window.draw(ring);
        }
        drawCenteredText(
            window, "Main Lagi", font, fontLoaded,
            btnLeftX + 214.f, btnY + btnH / 2.f - 2.f, 34, sf::Color::White, true
        );

        bool hoverHome = pointInRect(mousePosition, btnRightX, btnY, btnW, btnH);
        roundedRect(
            window,
            btnRightX, btnY, btnW, btnH, btnR,
            hoverHome ? sf::Color(16, 115, 62) : sf::Color(8, 84, 44),
            hoverHome ? sf::Color(255, 232, 130) : GOLD,
            hoverHome ? 7.f : 6.f
        );
        if (homeIconLoaded) {
            drawCenteredIcon(window, texHomeIcon, true, btnRightX + 68.f, btnY + btnH / 2.f, 82.f);
        } else {
            sf::ConvexShape roof;
            roof.setPointCount(3);
            roof.setPoint(0, sf::Vector2f(btnRightX + 68.f, btnY + 22.f));
            roof.setPoint(1, sf::Vector2f(btnRightX + 46.f, btnY + 42.f));
            roof.setPoint(2, sf::Vector2f(btnRightX + 90.f, btnY + 42.f));
            roof.setFillColor(sf::Color::White);
            window.draw(roof);

            sf::RectangleShape houseBody(sf::Vector2f(32.f, 24.f));
            houseBody.setPosition(btnRightX + 52.f, btnY + 42.f);
            houseBody.setFillColor(sf::Color::White);
            window.draw(houseBody);
        }
        drawCenteredText(
            window, "Menu Utama", font, fontLoaded,
            btnRightX + 218.f, btnY + btnH / 2.f - 2.f, 33, sf::Color::White, true
        );
    }

    // ======== HALAMAN 4: PENGATURAN ========
    void updateSliderFromMouse(int sliderType, float mx) {
        const float trackX = 735.f;
        const float trackW = 374.f;
        float ratio = clampFloat((mx - trackX) / trackW, 0.f, 1.f);

        if (sliderType == 1) {
            musicVolume = ratio;
            if (musicVolume > 0.01f) {
                musicEnabled = true;
                savedMusicVolume = musicVolume;
            } else {
                musicEnabled = false;
            }
        } else if (sliderType == 2) {
            sfxVolume = ratio;
            if (sfxVolume > 0.01f) {
                sfxEnabled = true;
                savedSfxVolume = sfxVolume;
            } else {
                sfxEnabled = false;
            }
        }
        applyAudioVolumes();
    }

    void drawSettingRow(
        bool isMusic,
        float rowY,
        const std::string& label,
        bool enabled,
        float volume
    ) {
        const float rowX = 196.f;
        const float rowW = 1144.f;
        const float rowH = 136.f;
        const float rowR = rowH / 2.f;

        bool hoverRow = pointInRect(mousePosition, rowX, rowY, rowW, rowH);
        roundedRect(
            window,
            rowX, rowY, rowW, rowH, rowR,
            hoverRow ? sf::Color(8, 76, 42) : sf::Color(4, 52, 28),
            hoverRow ? sf::Color(255, 228, 125) : GOLD,
            3.f
        );

        float cy = rowY + rowH / 2.f;
        if (isMusic) {
            if (musikIconLoaded) {
                drawCenteredIcon(window, texMusikIcon, true, 294.f, cy, 135.f);
            } else {
                sf::CircleShape n1(13.f, 40);
                n1.setOrigin(13.f, 13.f);
                n1.setPosition(272.f, cy + 16.f);
                n1.setScale(1.25f, 0.82f);
                n1.setRotation(-24.f);
                n1.setFillColor(sf::Color::White);
                window.draw(n1);

                sf::CircleShape n2(13.f, 40);
                n2.setOrigin(13.f, 13.f);
                n2.setPosition(306.f, cy + 8.f);
                n2.setScale(1.25f, 0.82f);
                n2.setRotation(-24.f);
                n2.setFillColor(sf::Color::White);
                window.draw(n2);

                drawLine(window, sf::Vector2f(282.f, cy + 14.f), sf::Vector2f(282.f, cy - 26.f), 8.f, sf::Color::White);
                drawLine(window, sf::Vector2f(316.f, cy + 6.f), sf::Vector2f(316.f, cy - 34.f), 8.f, sf::Color::White);

                sf::ConvexShape beam;
                beam.setPointCount(4);
                beam.setPoint(0, sf::Vector2f(282.f, cy - 26.f));
                beam.setPoint(1, sf::Vector2f(316.f, cy - 34.f));
                beam.setPoint(2, sf::Vector2f(316.f, cy - 20.f));
                beam.setPoint(3, sf::Vector2f(282.f, cy - 12.f));
                beam.setFillColor(sf::Color::White);
                window.draw(beam);
            }
        } else {
            if (voiceIconLoaded) {
                drawCenteredIcon(window, texVoiceIcon, true, 294.f, cy, 135.f);
            } else {
                sf::ConvexShape spk;
                spk.setPointCount(6);
                spk.setPoint(0, sf::Vector2f(262.f, cy - 12.f));
                spk.setPoint(1, sf::Vector2f(278.f, cy - 12.f));
                spk.setPoint(2, sf::Vector2f(300.f, cy - 28.f));
                spk.setPoint(3, sf::Vector2f(300.f, cy + 28.f));
                spk.setPoint(4, sf::Vector2f(278.f, cy + 12.f));
                spk.setPoint(5, sf::Vector2f(262.f, cy + 12.f));
                spk.setFillColor(sf::Color::White);
                window.draw(spk);
            }
        }

        if (enabled && volume > 0.01f) {
            for (int wave = 0; wave < 2; wave++) {
                float rad = (wave == 0) ? 18.f : 28.f;
                for (int s = 0; s < 18; s++) {
                    float a1 = (-52.f + s * (104.f / 18.f)) * PI / 180.f;
                    float a2 = (-52.f + (s + 1) * (104.f / 18.f)) * PI / 180.f;
                    drawLine(
                        window,
                        sf::Vector2f(292.f + rad * std::cos(a1), cy + rad * std::sin(a1)),
                        sf::Vector2f(292.f + rad * std::cos(a2), cy + rad * std::sin(a2)),
                        4.f,
                        sf::Color::White
                    );
                }
            }
        }

        if (fontLoaded) {
            sf::Text lbl(label, font, 46);
            lbl.setStyle(sf::Text::Bold);
            lbl.setFillColor(sf::Color::White);
            sf::FloatRect b = lbl.getLocalBounds();
            lbl.setOrigin(b.left, b.top + b.height / 2.f);
            lbl.setPosition(376.f, cy - 2.f);
            window.draw(lbl);
        }

        const float trackX = 735.f;
        const float trackW = 374.f;
        const float trackH = 10.f;
        float effVol = enabled ? clampFloat(volume, 0.f, 1.f) : 0.f;
        float activeW = trackW * effVol;

        roundedRect(window, trackX, cy - trackH / 2.f, trackW, trackH, 5.f, sf::Color(115, 122, 118));
        if (activeW > 1.f) {
            roundedRect(window, trackX, cy - trackH / 2.f, activeW, trackH, 5.f, sf::Color::White);
        }

        float knobX = trackX + activeW;
        sf::CircleShape knob(13.f);
        knob.setOrigin(13.f, 13.f);
        knob.setPosition(knobX, cy);
        knob.setFillColor(sf::Color::White);
        window.draw(knob);

        const float swW = 128.f;
        const float swH = 68.f;
        const float swX = 1168.f;
        const float swY = cy - swH / 2.f;

        roundedRect(
            window,
            swX, swY, swW, swH, swH / 2.f,
            enabled ? sf::Color(208, 152, 46) : sf::Color(35, 58, 45),
            enabled ? sf::Color(238, 198, 95) : sf::Color(95, 115, 102),
            2.f
        );

        float thumbR = 26.f;
        float thumbX = enabled ? (swX + swW - swH / 2.f) : (swX + swH / 2.f);
        sf::CircleShape thumb(thumbR);
        thumb.setOrigin(thumbR, thumbR);
        thumb.setPosition(thumbX, cy);
        thumb.setFillColor(sf::Color::White);
        window.draw(thumb);
    }

    void renderSettingsScreen() {
        window.clear(sf::Color(8, 36, 20));
        if (pengaturanBgLoaded) {
            window.draw(spritePengaturanBg);
        } else {
            roundedRect(window, 19.f, 11.f, 1498.f, 842.f, 28.f, sf::Color(6, 44, 24), GOLD, 8.f);
            drawCenteredText(window, "Pengaturan", titleFont, titleFontLoaded, 768.f, 165.f, 76, sf::Color(244, 218, 128), true);
        }

        const float backCx = 82.f;
        const float backCy = 86.f;
        const float backR = 42.f;
        bool hoverBack = length(mousePosition - sf::Vector2f(backCx, backCy)) <= backR;

        sf::CircleShape backRing(backR);
        backRing.setOrigin(backR, backR);
        backRing.setPosition(backCx, backCy);
        backRing.setFillColor(hoverBack ? sf::Color(12, 72, 40) : sf::Color(4, 38, 21));
        backRing.setOutlineThickness(hoverBack ? 4.5f : 3.f);
        backRing.setOutlineColor(hoverBack ? sf::Color(255, 232, 130) : GOLD);
        window.draw(backRing);

        drawLine(window, sf::Vector2f(backCx - 16.f, backCy), sf::Vector2f(backCx + 16.f, backCy), 8.f, sf::Color::White);
        sf::ConvexShape backArrow;
        backArrow.setPointCount(3);
        backArrow.setPoint(0, sf::Vector2f(backCx - 20.f, backCy));
        backArrow.setPoint(1, sf::Vector2f(backCx - 2.f, backCy - 16.f));
        backArrow.setPoint(2, sf::Vector2f(backCx - 2.f, backCy + 16.f));
        backArrow.setFillColor(sf::Color::White);
        window.draw(backArrow);

        drawSettingRow(true, 316.f, "Musik", musicEnabled, musicVolume);
        drawSettingRow(false, 496.f, "Efek Suara", sfxEnabled, sfxVolume);
    }

    // ======== HALAMAN 3: PERMAINAN BILLIARD ========
    void background() {
        window.clear(BG);
        roundedRect(window, 19.f, 11.f, 1498.f, 842.f, 28.f, sf::Color(0, 48, 28), GOLD, 8.f);
        sf::RectangleShape inner(sf::Vector2f(1460.f, 804.f));
        inner.setPosition(38.f, 30.f);
        inner.setFillColor(sf::Color(0, 49, 29));
        window.draw(inner);
    }

    void sidePanels() {
        int remaining = 0;
        for (size_t i = 0; i < targetBalls.size(); i++) {
            if (targetBalls[i].active) remaining++;
        }
        int masuk = 15 - remaining;

        roundedRect(window, 49.f, 257.f, 176.f, 98.f, 29.f, sf::Color(0, 38, 25), GOLD, 3.f);
        drawText("Bola Tersisa", 68.f, 272.f, 22, sf::Color::White);
        drawText(intToString(remaining), 121.f, 308.f, 28, sf::Color::White);

        roundedRect(window, 49.f, 375.f, 176.f, 98.f, 29.f, sf::Color(0, 38, 25), GOLD, 3.f);
        drawText("Bola Masuk", 68.f, 390.f, 22, sf::Color::White);
        drawText(intToString(masuk), 121.f, 426.f, 28, sf::Color::White);
    }

    void drawIndicator() {
        roundedRect(
            window,
            1310.f, 308.f, 42.f, 352.f, 4.f,
            sf::Color(4, 19, 15),
            sf::Color(185, 185, 175), 2.f
        );

        const int numCells = 10;
        float ratio = 0.f;
        if (charging) {
            ratio = clampFloat(power / MAX_POWER, 0.f, 1.f);
        }
        int activeCells = static_cast<int>(std::ceil(ratio * numCells));

        for (int i = 0; i < numCells; i++) {
            sf::RectangleShape cell(sf::Vector2f(28.f, 28.f));
            cell.setPosition(1317.f, 326.f + i * 32.f);
            int cellFromBottom = numCells - i;
            bool isLit = (ratio > 0.f) && (cellFromBottom <= activeCells);
            if (!isLit) {
                cell.setFillColor(sf::Color(55, 65, 60));
            } else if (cellFromBottom <= 4) {
                cell.setFillColor(sf::Color(90, 220, 120));
            } else if (cellFromBottom <= 7) {
                cell.setFillColor(sf::Color(250, 205, 50));
            } else {
                cell.setFillColor(sf::Color(235, 70, 55));
            }
            cell.setOutlineThickness(1.5f);
            cell.setOutlineColor(sf::Color(100, 105, 100));
            window.draw(cell);
        }
    }

    void rightControls() {
        drawIndicator();

        float cy[4] = {330.f, 435.f, 540.f, 645.f};
        for (int i = 0; i < 4; i++) {
            sf::CircleShape button(42.f);
            button.setOrigin(42.f, 42.f);
            button.setPosition(1434.f, cy[i]);
            button.setFillColor(sf::Color(0, 45, 27));
            button.setOutlineThickness(4.f);
            button.setOutlineColor(GOLD);
            window.draw(button);
        }

        // 1. Tombol Pause
        sf::RectangleShape pause1(sf::Vector2f(12.f, 43.f));
        sf::RectangleShape pause2(sf::Vector2f(12.f, 43.f));
        pause1.setPosition(1418.f, 307.f);
        pause2.setPosition(1441.f, 307.f);
        pause1.setFillColor(sf::Color::White);
        pause2.setFillColor(sf::Color::White);
        window.draw(pause1);
        window.draw(pause2);

        // 2. Tombol Voice / Efek Suara
        if (voiceIconLoaded) {
            sf::Color voiceTint = (sfxEnabled && sfxVolume > 0.01f)
                ? sf::Color::White
                : sf::Color(235, 115, 105);
            drawCenteredIcon(window, texVoiceIcon, true, 1434.f, 435.f, 92.f, voiceTint);
        } else {
            sf::ConvexShape speaker;
            speaker.setPointCount(6);
            speaker.setPoint(0, sf::Vector2f(1405.f, 421.f));
            speaker.setPoint(1, sf::Vector2f(1418.f, 421.f));
            speaker.setPoint(2, sf::Vector2f(1440.f, 405.f));
            speaker.setPoint(3, sf::Vector2f(1440.f, 465.f));
            speaker.setPoint(4, sf::Vector2f(1418.f, 449.f));
            speaker.setPoint(5, sf::Vector2f(1405.f, 449.f));
            speaker.setFillColor(sf::Color::White);
            window.draw(speaker);

            if (!(sfxEnabled && sfxVolume > 0.01f)) {
                drawLine(window, sf::Vector2f(1448.f, 423.f), sf::Vector2f(1466.f, 447.f), 3.5f, sf::Color(235, 80, 70));
                drawLine(window, sf::Vector2f(1466.f, 423.f), sf::Vector2f(1448.f, 447.f), 3.5f, sf::Color(235, 80, 70));
            }
        }

        // 3. Tombol Musik
        if (musikIconLoaded) {
            sf::Color musicTint = (musicEnabled && musicVolume > 0.01f)
                ? sf::Color::White
                : sf::Color(235, 115, 105);
            drawCenteredIcon(window, texMusikIcon, true, 1434.f, 540.f, 92.f, musicTint);
        } else {
            sf::CircleShape note1(9.f, 40);
            note1.setOrigin(9.f, 9.f);
            note1.setPosition(1415.f, 558.f);
            note1.setScale(1.25f, 0.8f);
            note1.setRotation(-25.f);
            note1.setFillColor(sf::Color::White);
            window.draw(note1);

            sf::CircleShape note2(9.f, 40);
            note2.setOrigin(9.f, 9.f);
            note2.setPosition(1437.f, 550.f);
            note2.setScale(1.25f, 0.8f);
            note2.setRotation(-25.f);
            note2.setFillColor(sf::Color::White);
            window.draw(note2);

            drawLine(window, sf::Vector2f(1422.f, 557.f), sf::Vector2f(1422.f, 516.f), 6.f, sf::Color::White);
            drawLine(window, sf::Vector2f(1444.f, 549.f), sf::Vector2f(1444.f, 508.f), 6.f, sf::Color::White);

            sf::ConvexShape musicBeam;
            musicBeam.setPointCount(4);
            musicBeam.setPoint(0, sf::Vector2f(1422.f, 516.f));
            musicBeam.setPoint(1, sf::Vector2f(1444.f, 508.f));
            musicBeam.setPoint(2, sf::Vector2f(1444.f, 520.f));
            musicBeam.setPoint(3, sf::Vector2f(1422.f, 528.f));
            musicBeam.setFillColor(sf::Color::White);
            window.draw(musicBeam);

            if (!(musicEnabled && musicVolume > 0.01f)) {
                drawLine(window, sf::Vector2f(1448.f, 528.f), sf::Vector2f(1466.f, 552.f), 3.5f, sf::Color(235, 80, 70));
                drawLine(window, sf::Vector2f(1466.f, 528.f), sf::Vector2f(1448.f, 552.f), 3.5f, sf::Color(235, 80, 70));
            }
        }

        // 4. Tombol Setting
        float centerX = 1434.f;
        float centerY = 645.f;
        if (settingIconLoaded) {
            drawCenteredIcon(window, texSettingIcon, true, centerX, centerY, 92.f);
        } else {
            sf::ConvexShape gear;
            gear.setPointCount(32);
            for (int i = 0; i < 32; i++) {
                float angle = (i * 360.f / 32.f - 90.f) * PI / 180.f;
                float radius = (i % 4 == 0 || i % 4 == 1) ? 29.f : 23.f;
                gear.setPoint(i, sf::Vector2f(
                    centerX + radius * std::cos(angle),
                    centerY + radius * std::sin(angle)
                ));
            }
            gear.setFillColor(sf::Color::White);
            window.draw(gear);

            sf::CircleShape gearCenter(10.f);
            gearCenter.setOrigin(10.f, 10.f);
            gearCenter.setPosition(centerX, centerY);
            gearCenter.setFillColor(sf::Color(0, 45, 27));
            window.draw(gearCenter);
        }
    }

    // ======== OVERLAY MENU PAUSE ========
    void renderPauseOverlay() {
        sf::RectangleShape dimOverlay(sf::Vector2f(1536.f, 864.f));
        dimOverlay.setPosition(0.f, 0.f);
        dimOverlay.setFillColor(sf::Color(0, 0, 0, 165));
        window.draw(dimOverlay);

        const float boxW = 682.f;
        const float boxH = 688.f;
        const float boxX = (1536.f - boxW) / 2.f;
        const float boxY = 88.f;
        roundedRect(
            window,
            boxX, boxY, boxW, boxH, 46.f,
            sf::Color(2, 46, 23),
            sf::Color(238, 211, 122),
            4.f
        );

        roundedRect(window, 604.f, 120.f, 24.f, 80.f, 5.f, sf::Color(246, 211, 101));
        roundedRect(window, 642.f, 120.f, 24.f, 80.f, 5.f, sf::Color(246, 211, 101));

        if (titleFontLoaded) {
            sf::Text pauseTitle("Pause", titleFont, 88);
            pauseTitle.setStyle(sf::Text::Bold);
            pauseTitle.setFillColor(sf::Color(246, 224, 138));
            pauseTitle.setPosition(694.f, 106.f);
            window.draw(pauseTitle);
        }

        const float btnW = 492.f;
        const float btnH = 82.f;
        const float btnX = (1536.f - btnW) / 2.f;
        const float btnY[4] = {288.f, 406.f, 524.f, 642.f};

        for (int i = 0; i < 4; i++) {
            bool isHover = pointInRect(mousePosition, btnX, btnY[i], btnW, btnH);
            sf::Color outerFill = isHover ? sf::Color(15, 118, 66) : sf::Color(8, 86, 46);
            sf::Color innerFill = isHover ? sf::Color(8, 72, 38) : sf::Color(4, 46, 23);
            sf::Color borderColor = isHover ? sf::Color(255, 236, 140) : sf::Color(218, 197, 132);
            roundedRect(window, btnX, btnY[i], btnW, btnH, 41.f, outerFill, borderColor, isHover ? 3.5f : 2.5f);
            roundedRect(window, btnX + 4.f, btnY[i] + 10.f, btnW - 8.f, btnH - 14.f, 35.f, innerFill);
        }

        const float iconCx = 608.f;
        const float iconBox = 115.f;
        const float textX = 692.f;

        {
            float cy = btnY[0] + btnH / 2.f;
            if (playIconLoaded) {
                drawCenteredIcon(window, texPlayIcon, true, iconCx, cy, iconBox);
            } else {
                sf::ConvexShape playIcon;
                playIcon.setPointCount(3);
                playIcon.setPoint(0, sf::Vector2f(iconCx - 16.f, cy - 22.f));
                playIcon.setPoint(1, sf::Vector2f(iconCx - 16.f, cy + 22.f));
                playIcon.setPoint(2, sf::Vector2f(iconCx + 20.f, cy));
                playIcon.setFillColor(sf::Color::White);
                window.draw(playIcon);
            }
            if (fontLoaded) {
                sf::Text txt("Lanjutkan", font, 34);
                txt.setStyle(sf::Text::Bold);
                txt.setFillColor(sf::Color::White);
                txt.setPosition(textX, btnY[0] + 20.f);
                window.draw(txt);
            }
        }

        {
            float cy = btnY[1] + btnH / 2.f;
            if (restartIconLoaded) {
                drawCenteredIcon(window, texRestartIcon, true, iconCx, cy, iconBox);
            } else {
                float r = 21.f;
                bool isHover = pointInRect(mousePosition, btnX, btnY[1], btnW, btnH);
                sf::Color innerFill = isHover ? sf::Color(8, 72, 38) : sf::Color(4, 46, 23);
                sf::CircleShape outerRing(r, 48);
                outerRing.setOrigin(r, r);
                outerRing.setPosition(iconCx, cy);
                outerRing.setFillColor(sf::Color::White);
                window.draw(outerRing);

                float innerR = r - 5.2f;
                sf::CircleShape hole(innerR, 48);
                hole.setOrigin(innerR, innerR);
                hole.setPosition(iconCx, cy);
                hole.setFillColor(innerFill);
                window.draw(hole);
            }
            if (fontLoaded) {
                sf::Text txt("Restart", font, 34);
                txt.setStyle(sf::Text::Bold);
                txt.setFillColor(sf::Color::White);
                txt.setPosition(textX, btnY[1] + 20.f);
                window.draw(txt);
            }
        }

        {
            float cy = btnY[2] + btnH / 2.f;
            if (voiceIconLoaded) {
                drawCenteredIcon(window, texVoiceIcon, true, iconCx, cy, iconBox);
            } else {
                sf::ConvexShape spk;
                spk.setPointCount(6);
                spk.setPoint(0, sf::Vector2f(iconCx - 18.f, cy - 10.f));
                spk.setPoint(1, sf::Vector2f(iconCx - 6.f, cy - 10.f));
                spk.setPoint(2, sf::Vector2f(iconCx + 10.f, cy - 22.f));
                spk.setPoint(3, sf::Vector2f(iconCx + 10.f, cy + 22.f));
                spk.setPoint(4, sf::Vector2f(iconCx - 6.f, cy + 10.f));
                spk.setPoint(5, sf::Vector2f(iconCx - 18.f, cy + 10.f));
                spk.setFillColor(sf::Color::White);
                window.draw(spk);
            }
            if (fontLoaded) {
                sf::Text txt("Pengaturan Suara", font, 30);
                txt.setStyle(sf::Text::Bold);
                txt.setFillColor(sf::Color::White);
                txt.setPosition(textX, btnY[2] + 22.f);
                window.draw(txt);
            }
        }

        {
            float cy = btnY[3] + btnH / 2.f;
            if (exitIconLoaded) {
                drawCenteredIcon(window, texExitIcon, true, iconCx, cy, iconBox);
            } else {
                drawLine(window, sf::Vector2f(iconCx - 18.f, cy - 22.f), sf::Vector2f(iconCx + 8.f, cy - 22.f), 4.5f, sf::Color::White);
                drawLine(window, sf::Vector2f(iconCx - 18.f, cy - 22.f), sf::Vector2f(iconCx - 18.f, cy + 22.f), 4.5f, sf::Color::White);
                drawLine(window, sf::Vector2f(iconCx - 18.f, cy + 22.f), sf::Vector2f(iconCx + 8.f, cy + 22.f), 4.5f, sf::Color::White);
                drawLine(window, sf::Vector2f(iconCx - 2.f, cy), sf::Vector2f(iconCx + 28.f, cy), 4.5f, sf::Color::White);
            }
            if (fontLoaded) {
                sf::Text txt("Keluar", font, 34);
                txt.setStyle(sf::Text::Bold);
                txt.setFillColor(sf::Color::White);
                txt.setPosition(textX, btnY[3] + 20.f);
                window.draw(txt);
            }
        }
    }

    void drawAim() {
        if (!allBallsStopped() || gameOver || ballInHand || isPaused) return;
        sf::Vector2f direction = normalize(aimDirection);
        if (length(direction) == 0.f) return;

        sf::Vector2f start = cueBall.pos + direction * BALL_RADIUS;
        sf::Vector2f end = cueBall.pos + direction * 420.f;
        drawDottedLine(window, start, end, 3.5f, 15.f, sf::Color(225, 230, 214));

        sf::Vector2f backStart = cueBall.pos - direction * BALL_RADIUS;
        sf::Vector2f backEnd = cueBall.pos - direction * 60.f;
        drawDottedLine(window, backStart, backEnd, 3.5f, 15.f, sf::Color(225, 230, 214));

        for (size_t i = 0; i < targetBalls.size(); i++) {
            const Ball& b = targetBalls[i];
            if (!b.active) continue;
            sf::Vector2f toBall = b.pos - cueBall.pos;
            float projection = dot(toBall, direction);
            if (projection <= 0.f) continue;

            sf::Vector2f closest = cueBall.pos + direction * projection;
            float distanceToLine = length(b.pos - closest);
            float hitThreshold = cueBall.radius + b.radius;
            if (distanceToLine < hitThreshold) {
                float backDist = std::sqrt(std::max(0.f, hitThreshold * hitThreshold - distanceToLine * distanceToLine));
                sf::Vector2f impactCuePos = closest - direction * backDist;
                sf::Vector2f targetDirection = normalize(b.pos - impactCuePos);
                sf::Vector2f targetStart = b.pos + targetDirection * b.radius;
                sf::Vector2f targetEnd = targetStart + targetDirection * 150.f;
                drawDottedLine(window, targetStart, targetEnd, 3.5f, 15.f, sf::Color(225, 230, 214));
                break;
            }
        }
    }

    bool allBallsStopped() const {
        if (cueBall.isMoving()) return false;
        for (size_t i = 0; i < targetBalls.size(); i++) {
            if (targetBalls[i].isMoving()) return false;
        }
        return true;
    }

    int groupOfBall(int number) const {
        if (number >= 1 && number <= 7) return GROUP_SOLID;
        if (number >= 9 && number <= 15) return GROUP_STRIPE;
        return GROUP_OPEN;
    }

    int countRemainingGroup(int playerIndex) const {
        int group = playerGroup[playerIndex];
        if (group == GROUP_OPEN) return 0;
        int count = 0;
        for (size_t i = 0; i < targetBalls.size(); i++) {
            if (targetBalls[i].active && groupOfBall(targetBalls[i].number) == group) count++;
        }
        return count;
    }

    bool isNumberPocketedThisShot(int number) const {
        for (size_t i = 0; i < pocketedThisShot.size(); i++) {
            if (pocketedThisShot[i] == number) return true;
        }
        return false;
    }

    void beginShot(sf::Vector2f direction, float shotPower) {
        firstHitNumber = 0;
        ownBallsAtShotStart = countRemainingGroup(turnManager.getCurrentPlayer());
        pocketedThisShot.clear();
        cueBallPocketed = false;
        railContactThisShot = false;
        foulThisShot = false;
        shotCollisions = 0;

        chargePower = clampFloat(shotPower, BASE_POWER, MAX_POWER);
        lastPowerRatio = clampFloat(chargePower / MAX_POWER, 0.f, 1.f);

        sf::Vector2f dir = normalize(direction);
        if (length(dir) > 0.f) {
            aimDirection = dir;
            cueBall.shoot(dir, chargePower);
            shotInProgress = true;
            cueHitAnim = 24.f * lastPowerRatio;
        }
        aiWaitingToShoot = false;
    }

    void triggerMatchEnd(int winner, const std::string& msg) {
        winnerIndex = winner;
        gameMessage = msg;
        gameOver = true;
        resultTransitionPending = true;
        resultDelayClock.restart();
        playMatchEndSfx(winner);
    }

    void finishShot() {
        int current = turnManager.getCurrentPlayer();
        int opponent = (current + 1) % 2;
        bool pocketedEight = isNumberPocketedThisShot(8);

        bool legal = true;
        if (firstHitNumber == 0) legal = false;
        if (playerGroup[current] == GROUP_OPEN && firstHitNumber == 8) legal = false;
        if (playerGroup[current] != GROUP_OPEN && firstHitNumber != 0) {
            if (firstHitNumber == 8 && ownBallsAtShotStart > 0) legal = false;
            else if (firstHitNumber != 8 && groupOfBall(firstHitNumber) != playerGroup[current]) legal = false;
        }
        if (cueBallPocketed) legal = false;
        if (pocketedThisShot.empty() && !railContactThisShot) legal = false;
        if (!legal) foulThisShot = true;

        if (pocketedEight) {
            if (playerGroup[current] != GROUP_OPEN) {
                for (size_t i = 0; i < pocketedThisShot.size(); i++) {
                    int number = pocketedThisShot[i];
                    if (number == 8) continue;
                    int owner = -1;
                    int ballGrp = groupOfBall(number);
                    if (ballGrp == playerGroup[current]) owner = current;
                    else if (ballGrp == playerGroup[opponent]) owner = opponent;
                    if (owner != -1) {
                        for (size_t j = 0; j < targetBalls.size(); j++) {
                            if (targetBalls[j].number == number) {
                                score.addScore(owner, 1);
                                score.addCapturedBall(owner, targetBalls[j].color, targetBalls[j].number);
                                break;
                            }
                        }
                    }
                }
            }

            if (!foulThisShot && playerGroup[current] != GROUP_OPEN && ownBallsAtShotStart == 0 && firstHitNumber == 8) {
                score.addScore(current, 1);
                std::string winMsg = (current == 0)
                    ? "P1 MENANG!"
                    : ((gameMode == MODE_SINGLE) ? "COMPUTER MENANG!" : "P2 MENANG!");
                triggerMatchEnd(current, winMsg);
            } else {
                std::string winMsg = (opponent == 0)
                    ? "P1 MENANG! FOUL 8-BALL"
                    : ((gameMode == MODE_SINGLE) ? "COMPUTER MENANG! FOUL 8-BALL" : "P2 MENANG! FOUL 8-BALL");
                triggerMatchEnd(opponent, winMsg);
            }
            return;
        }

        if (foulThisShot) {
            if (playerGroup[current] != GROUP_OPEN) {
                for (size_t i = 0; i < pocketedThisShot.size(); i++) {
                    int number = pocketedThisShot[i];
                    if (number == 8) continue;
                    int owner = -1;
                    int ballGrp = groupOfBall(number);
                    if (ballGrp == playerGroup[current]) owner = current;
                    else if (ballGrp == playerGroup[opponent]) owner = opponent;
                    if (owner != -1) {
                        for (size_t j = 0; j < targetBalls.size(); j++) {
                            if (targetBalls[j].number == number) {
                                score.addScore(owner, 1);
                                score.addCapturedBall(owner, targetBalls[j].color, targetBalls[j].number);
                                break;
                            }
                        }
                    }
                }
            }
            turnManager.switchTurn();
            ballInHand = true;
            cueBallPocketed = true;
            cueBall.pos = sf::Vector2f(578.f, 518.f);
            cueBall.stop();
            gameMessage = "FOUL! Lawan mendapat ball in hand";
            return;
        }

        if (playerGroup[current] == GROUP_OPEN) {
            for (size_t i = 0; i < pocketedThisShot.size(); i++) {
                int number = pocketedThisShot[i];
                if (number >= 1 && number <= 7) {
                    playerGroup[current] = GROUP_SOLID;
                    playerGroup[opponent] = GROUP_STRIPE;
                    break;
                }
                if (number >= 9 && number <= 15) {
                    playerGroup[current] = GROUP_STRIPE;
                    playerGroup[opponent] = GROUP_SOLID;
                    break;
                }
            }
        }

        bool ownBallPocketed = false;
        for (size_t i = 0; i < pocketedThisShot.size(); i++) {
            int number = pocketedThisShot[i];
            if (number == 8) continue;
            int owner = -1;
            int ballGrp = groupOfBall(number);
            if (ballGrp == playerGroup[current]) {
                owner = current;
                ownBallPocketed = true;
            } else if (ballGrp == playerGroup[opponent]) {
                owner = opponent;
            }
            if (owner != -1) {
                for (size_t j = 0; j < targetBalls.size(); j++) {
                    if (targetBalls[j].number == number) {
                        score.addScore(owner, 1);
                        score.addCapturedBall(owner, targetBalls[j].color, targetBalls[j].number);
                        break;
                    }
                }
            }
        }

        if (!ownBallPocketed) {
            turnManager.switchTurn();
        }
        gameMessage = ownBallPocketed ? "Bola sendiri masuk - lanjut giliran" : "Giliran pemain berikutnya";
    }

    void updateAITurn() {
        if (gameMode != MODE_SINGLE || turnManager.getCurrentPlayer() != 1 || gameOver ||
            shotInProgress || !allBallsStopped() || isPaused) {
            return;
        }

        if (ballInHand) {
            sf::Vector2f candidates[5] = {
                sf::Vector2f(430.f, 478.f),
                sf::Vector2f(460.f, 380.f),
                sf::Vector2f(460.f, 575.f),
                sf::Vector2f(578.f, 478.f),
                sf::Vector2f(520.f, 440.f)
            };
            for (int c = 0; c < 5; c++) {
                bool ok = !table.checkPocket(candidates[c]);
                for (size_t i = 0; i < targetBalls.size() && ok; i++) {
                    if (targetBalls[i].active && length(targetBalls[i].pos - candidates[c]) < BALL_RADIUS * 2.f + 8.f) {
                        ok = false;
                    }
                }
                if (ok) {
                    cueBall.pos = candidates[c];
                    break;
                }
            }
            cueBall.stop();
            ballInHand = false;
        }

        if (!aiWaitingToShoot) {
            int computerGroup = playerGroup[1];
            int remainingComputer = countRemainingGroup(1);
            const Ball* chosen = NULL;

            for (size_t i = 0; i < targetBalls.size(); i++) {
                const Ball& b = targetBalls[i];
                if (!b.active) continue;
                if (computerGroup == GROUP_OPEN && b.number != 8) {
                    chosen = &b;
                    break;
                }
                if (computerGroup != GROUP_OPEN && remainingComputer > 0 && groupOfBall(b.number) == computerGroup) {
                    chosen = &b;
                    break;
                }
                if (computerGroup != GROUP_OPEN && remainingComputer == 0 && b.number == 8) {
                    chosen = &b;
                    break;
                }
            }

            if (chosen == NULL) {
                for (size_t i = 0; i < targetBalls.size(); i++) {
                    if (targetBalls[i].active) {
                        chosen = &targetBalls[i];
                        break;
                    }
                }
            }

            if (chosen != NULL) {
                sf::Vector2f toTarget = chosen->pos - cueBall.pos;
                float jitter = ((std::rand() % 21) - 10) * 0.004f;
                float baseAngle = std::atan2(toTarget.y, toTarget.x) + jitter;
                aimDirection = sf::Vector2f(std::cos(baseAngle), std::sin(baseAngle));
                aiThinkClock.restart();
                aiThinkDelay = 0.75f;
                aiWaitingToShoot = true;
            }
        } else if (aiThinkClock.getElapsedTime().asSeconds() >= aiThinkDelay) {
            float aiPower = 720.f + static_cast<float>(std::rand() % 450);
            beginShot(aimDirection, aiPower);
        }
    }

    void checkCollision(Ball& a, Ball& b) {
        if (!a.active || !b.active) return;
        sf::Vector2f diff = b.pos - a.pos;
        float distance = length(diff);
        float minDistance = a.radius + b.radius;
        if (distance <= 0.f || distance >= minDistance) return;

        sf::Vector2f normal = diff / distance;
        float overlap = minDistance - distance;
        a.pos -= normal * (overlap / 2.f);
        b.pos += normal * (overlap / 2.f);

        sf::Vector2f relativeVelocity = b.velocity - a.velocity;
        float velocityAlongNormal = dot(relativeVelocity, normal);
        if (velocityAlongNormal > 0.f) return;

        if (a.number == 0 && b.number != 0 && firstHitNumber == 0) firstHitNumber = b.number;
        if (b.number == 0 && a.number != 0 && firstHitNumber == 0) firstHitNumber = a.number;

        stepCollisions++;
        shotCollisions++;

        float restitution = 0.92f;
        float impulse = -(1.f + restitution) * velocityAlongNormal / 2.f;
        sf::Vector2f impulseVector = normal * impulse;
        a.velocity -= impulseVector;
        b.velocity += impulseVector;
    }

    void checkWallCollision(Ball& ball) {
        if (!ball.active) return;
        if (ball.pos.x - ball.radius < LEFT_BOUND) {
            ball.pos.x = LEFT_BOUND + ball.radius;
            if (ball.velocity.x < 0.f) ball.velocity.x = -ball.velocity.x * 0.85f;
            railContactThisShot = true;
        }
        if (ball.pos.x + ball.radius > RIGHT_BOUND) {
            ball.pos.x = RIGHT_BOUND - ball.radius;
            if (ball.velocity.x > 0.f) ball.velocity.x = -ball.velocity.x * 0.85f;
            railContactThisShot = true;
        }
        if (ball.pos.y - ball.radius < TOP_BOUND) {
            ball.pos.y = TOP_BOUND + ball.radius;
            if (ball.velocity.y < 0.f) ball.velocity.y = -ball.velocity.y * 0.85f;
            railContactThisShot = true;
        }
        if (ball.pos.y + ball.radius > BOTTOM_BOUND) {
            ball.pos.y = BOTTOM_BOUND - ball.radius;
            if (ball.velocity.y > 0.f) ball.velocity.y = -ball.velocity.y * 0.85f;
            railContactThisShot = true;
        }
    }

    void checkPocketedBalls() {
        bool anyPocketed = false;
        if (cueBall.active && table.checkPocket(cueBall.pos)) {
            cueBall.pos = sf::Vector2f(578.f, 518.f);
            cueBall.stop();
            cueBallPocketed = true;
            anyPocketed = true;
        }

        for (size_t i = 0; i < targetBalls.size(); i++) {
            Ball& b = targetBalls[i];
            if (!b.active) continue;
            if (table.checkPocket(b.pos)) {
                pocketedThisShot.push_back(b.number);
                b.active = false;
                b.stop();
                anyPocketed = true;
            }
        }

        if (anyPocketed) {
            playHoleSfx();
        }
    }

    void updateBalls(float dt) {
        stepCollisions = 0;
        cueBall.update(dt);
        for (size_t i = 0; i < targetBalls.size(); i++) {
            targetBalls[i].update(dt);
        }

        for (size_t i = 0; i < targetBalls.size(); i++) {
            checkCollision(cueBall, targetBalls[i]);
        }
        for (size_t i = 0; i < targetBalls.size(); i++) {
            for (size_t j = i + 1; j < targetBalls.size(); j++) {
                checkCollision(targetBalls[i], targetBalls[j]);
            }
        }

        if (stepCollisions >= 3 || (stepCollisions == 2 && shotCollisions <= 3)) {
            playBallMultiSfx();
        } else if (stepCollisions == 1 && shotCollisions == 1) {
            playBallSoloSfx();
        }

        checkPocketedBalls();

        checkWallCollision(cueBall);
        for (size_t i = 0; i < targetBalls.size(); i++) {
            checkWallCollision(targetBalls[i]);
        }

        checkPocketedBalls();
    }

    void processEvents() {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            if (event.type == sf::Event::MouseMoved) {
                mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                if (screenState == SCREEN_SETTINGS && draggingSlider != 0) {
                    updateSliderFromMouse(draggingSlider, mousePosition.x);
                }
                if (screenState == SCREEN_PLAY && !isPaused && !gameOver && allBallsStopped() && !charging) {
                    bool humanTurn = (gameMode == MODE_MULTI) || (turnManager.getCurrentPlayer() == 0);
                    if (humanTurn && !ballInHand) {
                        sf::Vector2f diff = mousePosition - cueBall.pos;
                        if (length(diff) > 1.f) {
                            aimDirection = normalize(diff);
                        }
                    }
                }
            }

            if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
                draggingSlider = 0;
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape || event.key.code == sf::Keyboard::P) {
                    if (screenState == SCREEN_SETTINGS) {
                        playClickSfx();
                        closeSettings();
                    } else if (screenState == SCREEN_PLAY && !gameOver) {
                        playClickSfx();
                        isPaused = !isPaused;
                        charging = false;
                        power = 0.f;
                    } else if (screenState == SCREEN_MODE && event.key.code == sf::Keyboard::Escape) {
                        playClickSfx();
                        screenState = SCREEN_HOME;
                    } else if (screenState == SCREEN_HOME && event.key.code == sf::Keyboard::Escape) {
                        playClickSfx();
                        window.close();
                    }
                }
                if (event.key.code == sf::Keyboard::R && (screenState == SCREEN_PLAY || screenState == SCREEN_RESULT) && !isPaused) {
                    playClickSfx();
                    startMatch(gameMode);
                }
            }

            if (screenState == SCREEN_HOME) {
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    mousePosition = clickPos;
                    if (menu.isHoverHomeMain(mousePosition)) {
                        playClickSfx();
                        screenState = SCREEN_MODE;
                    } else if (menu.isHoverHomeExit(mousePosition)) {
                        playClickSfx();
                        window.close();
                    }
                }
                continue;
            }

            if (screenState == SCREEN_MODE) {
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    mousePosition = clickPos;
                    if (menu.isHoverSingleMode(mousePosition)) {
                        playClickSfx();
                        startMatch(MODE_SINGLE);
                    } else if (menu.isHoverMultiMode(mousePosition)) {
                        playClickSfx();
                        startMatch(MODE_MULTI);
                    }
                }
                continue;
            }

            if (screenState == SCREEN_RESULT) {
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    mousePosition = clickPos;
                    if (pointInRect(clickPos, 289.f, 706.f, 356.f, 88.f)) {
                        playClickSfx();
                        startMatch(gameMode);
                    } else if (pointInRect(clickPos, 875.f, 706.f, 356.f, 88.f)) {
                        playClickSfx();
                        stopEndMatchSfx();
                        gameOver = false;
                        resultTransitionPending = false;
                        screenState = SCREEN_HOME;
                    }
                }
                continue;
            }

            if (screenState == SCREEN_SETTINGS) {
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    mousePosition = clickPos;
                    if (length(clickPos - sf::Vector2f(82.f, 86.f)) <= 42.f) {
                        playClickSfx();
                        closeSettings();
                        continue;
                    }
                    if (pointInRect(clickPos, 196.f, 316.f, 1144.f, 136.f)) {
                        playClickSfx();
                        if (pointInRect(clickPos, 1168.f, 316.f, 172.f, 136.f)) {
                            musicEnabled = !musicEnabled;
                            if (musicEnabled) {
                                musicVolume = (savedMusicVolume > 0.05f) ? savedMusicVolume : 0.65f;
                            } else {
                                if (musicVolume > 0.01f) savedMusicVolume = musicVolume;
                                musicVolume = 0.f;
                            }
                        } else {
                            draggingSlider = 1;
                            updateSliderFromMouse(1, clickPos.x);
                        }
                        applyAudioVolumes();
                        continue;
                    }
                    if (pointInRect(clickPos, 196.f, 496.f, 1144.f, 136.f)) {
                        if (pointInRect(clickPos, 1168.f, 496.f, 172.f, 136.f)) {
                            sfxEnabled = !sfxEnabled;
                            if (sfxEnabled) {
                                sfxVolume = (savedSfxVolume > 0.05f) ? savedSfxVolume : 0.75f;
                                playClickSfx();
                            } else {
                                if (sfxVolume > 0.01f) savedSfxVolume = sfxVolume;
                                sfxVolume = 0.f;
                            }
                        } else {
                            draggingSlider = 2;
                            updateSliderFromMouse(2, clickPos.x);
                            playClickSfx();
                        }
                        applyAudioVolumes();
                        continue;
                    }
                }
                continue;
            }

            if (screenState == SCREEN_PLAY && isPaused) {
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f clickPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    mousePosition = clickPos;
                    const float btnW = 492.f;
                    const float btnH = 82.f;
                    const float btnX = (1536.f - btnW) / 2.f;
                    if (pointInRect(clickPos, btnX, 288.f, btnW, btnH)) {
                        playClickSfx();
                        isPaused = false;
                    } else if (pointInRect(clickPos, btnX, 406.f, btnW, btnH)) {
                        playClickSfx();
                        startMatch(gameMode);
                    } else if (pointInRect(clickPos, btnX, 524.f, btnW, btnH)) {
                        playClickSfx();
                        openSettings(SCREEN_PLAY, true);
                    } else if (pointInRect(clickPos, btnX, 642.f, btnW, btnH)) {
                        playClickSfx();
                        isPaused = false;
                        screenState = SCREEN_MODE;
                    }
                }
                continue;
            }

            bool humanTurn = (gameMode == MODE_MULTI) || (turnManager.getCurrentPlayer() == 0);
            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f clickPos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                mousePosition = clickPos;

                if (length(clickPos - sf::Vector2f(1434.f, 330.f)) <= 42.f) {
                    playClickSfx();
                    isPaused = true;
                    charging = false;
                    power = 0.f;
                    continue;
                }
                if (length(clickPos - sf::Vector2f(1434.f, 435.f)) <= 42.f) {
                    sfxEnabled = !sfxEnabled;
                    if (sfxEnabled && sfxVolume <= 0.01f) {
                        sfxVolume = (savedSfxVolume > 0.05f) ? savedSfxVolume : 0.75f;
                    } else if (!sfxEnabled && sfxVolume > 0.01f) {
                        savedSfxVolume = sfxVolume;
                        sfxVolume = 0.f;
                    }
                    if (sfxEnabled) playClickSfx();
                    applyAudioVolumes();
                    continue;
                }
                if (length(clickPos - sf::Vector2f(1434.f, 540.f)) <= 42.f) {
                    playClickSfx();
                    musicEnabled = !musicEnabled;
                    if (musicEnabled && musicVolume <= 0.01f) {
                        musicVolume = (savedMusicVolume > 0.05f) ? savedMusicVolume : 0.65f;
                    } else if (!musicEnabled && musicVolume > 0.01f) {
                        savedMusicVolume = musicVolume;
                        musicVolume = 0.f;
                    }
                    applyAudioVolumes();
                    continue;
                }
                if (length(clickPos - sf::Vector2f(1434.f, 645.f)) <= 42.f) {
                    playClickSfx();
                    openSettings(SCREEN_PLAY, false);
                    continue;
                }

                if (gameOver || !humanTurn) continue;

                if (ballInHand && allBallsStopped()) {
                    bool inside =
                        clickPos.x > LEFT_BOUND + BALL_RADIUS &&
                        clickPos.x < RIGHT_BOUND - BALL_RADIUS &&
                        clickPos.y > TOP_BOUND + BALL_RADIUS &&
                        clickPos.y < BOTTOM_BOUND - BALL_RADIUS &&
                        !table.checkPocket(clickPos);

                    bool overlaps = false;
                    for (size_t i = 0; i < targetBalls.size(); i++) {
                        const Ball& b = targetBalls[i];
                        if (b.active && length(b.pos - clickPos) < b.radius + BALL_RADIUS + 4.f) {
                            overlaps = true;
                            break;
                        }
                    }

                    if (inside && !overlaps) {
                        cueBall.pos = clickPos;
                        cueBall.stop();
                        ballInHand = false;
                        gameMessage = "Posisi bola putih diatur - silakan bidik";
                    }
                    continue;
                }

                if (allBallsStopped() && !shotInProgress) {
                    sf::Vector2f diff = clickPos - cueBall.pos;
                    if (length(diff) > 1.f) {
                        aimDirection = normalize(diff);
                    }
                    charging = true;
                    power = BASE_POWER;
                    powerClock.restart();
                }
            }

            if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
                if (screenState == SCREEN_PLAY && !isPaused && charging) {
                    charging = false;
                    beginShot(aimDirection, power);
                    power = 0.f;
                }
            }
        }
    }

    void update(float dt) {
        updateMusicLoop();
        if (screenState != SCREEN_PLAY || isPaused) return;

        if (charging) {
            power = clampFloat(BASE_POWER + powerClock.getElapsedTime().asSeconds() * CHARGE_RATE, BASE_POWER, MAX_POWER);
        }

        if (cueHitAnim > 0.f) {
            cueHitAnim = std::max(0.f, cueHitAnim - 140.f * dt);
        }

        if (shotInProgress) {
            const int subSteps = 4;
            float subDt = dt / static_cast<float>(subSteps);
            for (int s = 0; s < subSteps; s++) {
                updateBalls(subDt);
            }
            if (allBallsStopped()) {
                shotInProgress = false;
                finishShot();
            }
        } else if (!gameOver) {
            updateAITurn();
        }

        if (gameOver && resultTransitionPending &&
            resultDelayClock.getElapsedTime().asSeconds() >= 0.85f) {
            resultTransitionPending = false;
            screenState = SCREEN_RESULT;
        }
    }

    void renderPlayScreen() {
        background();

        const sf::Texture* p1Tex = singlePlayerIconLoaded ? &texSinglePlayerIcon : NULL;
        bool p1Ok = singlePlayerIconLoaded;
        const sf::Texture* p2Tex = NULL;
        bool p2Ok = false;

        if (gameMode == MODE_SINGLE) {
            p2Tex = pcIconLoaded ? &texPcIcon : NULL;
            p2Ok = pcIconLoaded;
        } else {
            p2Tex = multiPlayerIconLoaded ? &texMultiPlayerIcon : (singlePlayerIconLoaded ? &texSinglePlayerIcon : NULL);
            p2Ok = multiPlayerIconLoaded || singlePlayerIconLoaded;
        }

        score.draw(window, font, turnManager.getCurrentPlayer(), p1Tex, p1Ok, p2Tex, p2Ok);
        sidePanels();
        table.draw(window);
        rightControls();

        for (size_t i = 0; i < targetBalls.size(); i++) {
            targetBalls[i].draw(window, font, fontLoaded);
        }
        cueBall.draw(window, font, fontLoaded);

        if (!gameOver && allBallsStopped() && !ballInHand) {
            drawAim();
            float pull = charging ? (clampFloat(power / MAX_POWER, 0.f, 1.f) * 90.f) : 0.f;
            cue.draw(window, cueBall.pos, aimDirection, pull, cueHitAnim);
        } else if (cueHitAnim > 0.f) {
            cue.draw(window, cueBall.pos, aimDirection, 0.f, cueHitAnim);
        }

        drawCenteredText(window, gameMessage, font, fontLoaded, 769.f, 795.f, 24, GOLD, true);

        if (isPaused) {
            renderPauseOverlay();
        }
    }

    void render() {
        if (screenState == SCREEN_HOME) {
            menu.renderHomeScreen(window, font, fontLoaded, mousePosition);
        } else if (screenState == SCREEN_MODE) {
            menu.renderModeScreen(window, font, fontLoaded, mousePosition);
        } else if (screenState == SCREEN_SETTINGS) {
            renderSettingsScreen();
        } else if (screenState == SCREEN_RESULT) {
            renderResultScreen();
        } else {
            renderPlayScreen();
        }
        window.display();
    }

public:
    Game()
        : window(sf::VideoMode(1536, 864), "Simulasi Permainan Billiard"),
          fontLoaded(false),
          titleFontLoaded(false),
          bgmLoaded(false),
          waitingForBgmLoop(false),
          clickSfxLoaded(false),
          ballSoloLoaded(false),
          soloSfxHasPlayedBefore(false),
          ballMultiLoaded(false),
          multiSfxHasPlayedBefore(false),
          holeSfxLoaded(false),
          holeSfxHasPlayedBefore(false),
          menangSfxLoaded(false),
          kalahSfxLoaded(false),
          pengaturanBgLoaded(false),
          kalahKomputerBgLoaded(false),
          menangKomputerBgLoaded(false),
          menangMultiBgLoaded(false),
          musikIconLoaded(false),
          voiceIconLoaded(false),
          playIconLoaded(false),
          restartIconLoaded(false),
          homeIconLoaded(false),
          exitIconLoaded(false),
          settingIconLoaded(false),
          pcIconLoaded(false),
          singlePlayerIconLoaded(false),
          multiPlayerIconLoaded(false),
          cueBall(sf::Vector2f(578.f, 518.f), BALL_RADIUS, sf::Color(245, 245, 245), 0),
          screenState(SCREEN_HOME),
          previousScreenState(SCREEN_HOME),
          gameMode(MODE_SINGLE),
          isPaused(false),
          resumePauseOnBack(false),
          musicEnabled(true),
          sfxEnabled(true),
          musicVolume(0.65f),
          sfxVolume(0.75f),
          savedMusicVolume(0.65f),
          savedSfxVolume(0.75f),
          draggingSlider(0),
          aiWaitingToShoot(false),
          aiThinkDelay(0.8f),
          aimDirection(1.f, 0.f),
          mousePosition(0.f, 0.f),
          charging(false),
          shotInProgress(false),
          power(0.f),
          chargePower(0.f),
          cueHitAnim(0.f),
          lastPowerRatio(0.f),
          gameOver(false),
          winnerIndex(-1),
          resultTransitionPending(false),
          ballInHand(false),
          foulThisShot(false),
          cueBallPocketed(false),
          railContactThisShot(false),
          firstHitNumber(0),
          ownBallsAtShotStart(0),
          stepCollisions(0),
          shotCollisions(0) {
        window.setFramerateLimit(60);
        playerGroup[0] = GROUP_OPEN;
        playerGroup[1] = GROUP_OPEN;
        loadAssets();
        setupBalls();
    }

    void run() {
        while (window.isOpen()) {
            float dt = frameClock.restart().asSeconds();
            if (dt > 0.05f) dt = 0.05f;
            processEvents();
            update(dt);
            render();
        }
    }
};

int main() {
    std::srand(static_cast<unsigned int>(std::time(NULL)));
    Game game;
    game.run();
    return 0;
}