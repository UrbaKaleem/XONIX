#include "LeaderboardGUI.h"
#include <sstream>
#include <iomanip>
#include <cmath>

LeaderboardGUI::LeaderboardGUI(sf::RenderWindow& window, sf::Font& font, Leaderboard* lb, ThemeColors* theme)
    : window(window), font(font), lb(lb), theme(theme),
      origin(80.f, 90.f), width(760.f), height(560.f),
      rowsPerPage(8), scrollOffset(0)
{
    rebuildStaticLayout();
    // BACK BUTTON SETUP
backButton.setSize(sf::Vector2f(150, 50));
backButton.setPosition(50, 20);
backButton.setFillColor(sf::Color(theme->tileR, theme->tileG, theme->tileB));

backLabel.setFont(font);
backLabel.setString("BACK");
backLabel.setCharacterSize(24);
backLabel.setPosition(90, 28);

}

void LeaderboardGUI::setRowsPerPage(int rows) {
    rowsPerPage = std::max(1, rows);
    rebuildStaticLayout();
}

void LeaderboardGUI::setTheme(ThemeColors* t) {
    theme = t;
    rebuildStaticLayout();
}


void LeaderboardGUI::rebuildStaticLayout() {
    // background fills area
    background.setPosition(origin);
    background.setSize({ width, height });
    background.setFillColor(sf::Color(theme->bgR, theme->bgG, theme->bgB));
    background.setOutlineThickness(3.f);
    background.setOutlineColor(sf::Color(theme->uiR, theme->uiG, theme->uiB));

    headerBar.setPosition(origin.x, origin.y);
    headerBar.setSize({ width, 72.f });
    headerBar.setFillColor(sf::Color(theme->uiR, theme->uiG, theme->uiB));
    headerBar.setOutlineThickness(0);

    // title
    titleText.setFont(font);
    titleText.setString("🏆 Leaderboard");
    titleText.setCharacterSize(30);
    titleText.setFillColor(textColor());
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(origin.x + 16.f, origin.y + 12.f);

    subtitleText.setFont(font);
    subtitleText.setString("Top players - theme aware UI");
    subtitleText.setCharacterSize(16);
    subtitleText.setFillColor(sf::Color(
        std::clamp(theme->uiR + 30, 0, 255),
        std::clamp(theme->uiG + 30, 0, 255),
        std::clamp(theme->uiB + 30, 0, 255)
    ));
    subtitleText.setPosition(origin.x + 16.f, origin.y + 44.f);
}

sf::Color LeaderboardGUI::uiColor() const {
    return sf::Color(theme->uiR, theme->uiG, theme->uiB);
}
sf::Color LeaderboardGUI::tileColor() const {
    return sf::Color(theme->tileR, theme->tileG, theme->tileB);
}
sf::Color LeaderboardGUI::accentColor() const {
    // pick player 1 color as accent (could vary by rank)
    return sf::Color(theme->p1R, theme->p1G, theme->p1B);
}
bool LeaderboardGUI::isDarkBackground() const {
    // luminance approximation
    float lum = 0.2126f*theme->bgR + 0.7152f*theme->bgG + 0.0722f*theme->bgB;
    return lum < 150.f;
}
sf::Color LeaderboardGUI::textColor() const {
    return isDarkBackground() ? sf::Color::White : sf::Color::Black;
}

void LeaderboardGUI::drawRow(const LBEntry& e, int rank, int rowIndex, int visibleIndex) {
    float rowH = (height - 80.f) / rowsPerPage; // give header 72 and some padding
    float y = origin.y + 80.f + rowIndex * rowH + 6.f;
    float x = origin.x + 12.f;
    float w = width - 24.f;
    float h = rowH - 12.f;

    // alternate row tint
    sf::RectangleShape rowRect({ w, h });
    rowRect.setPosition(x, y);
    if ((visibleIndex % 2) == 0) {
        // lighter tint
        sf::Color tint = tileColor();
        // blend with bg for subtlety
        sf::Color blended(
            (tint.r + theme->bgR) / 2,
            (tint.g + theme->bgG) / 2,
            (tint.b + theme->bgB) / 2,
            220
        );
        rowRect.setFillColor(blended);
    } else {
        rowRect.setFillColor(sf::Color(theme->bgR, theme->bgG, theme->bgB, 180));
    }
    rowRect.setOutlineThickness(2.f);
    rowRect.setOutlineColor(sf::Color(
        std::clamp(theme->uiR - 20, 0, 255),
        std::clamp(theme->uiG - 20, 0, 255),
        std::clamp(theme->uiB - 20, 0, 255)
    ));
    window.draw(rowRect);

    // Rank indicator box
    sf::RectangleShape rankBox({ 60.f, h - 8.f });
    rankBox.setPosition(x + 8.f, y + 4.f);
    rankBox.setFillColor(accentColor());
    rankBox.setOutlineThickness(1.f);
    rankBox.setOutlineColor(sf::Color::Black);
    window.draw(rankBox);

    sf::Text rankText;
    rankText.setFont(font);
    rankText.setString(std::to_string(rank));
    rankText.setCharacterSize(20);
    rankText.setFillColor(textColor());
    // center inside rankBox
    sf::FloatRect rBounds = rankText.getLocalBounds();
    rankText.setPosition(rankBox.getPosition().x + (rankBox.getSize().x - rBounds.width) / 2.f - rBounds.left,
                         rankBox.getPosition().y + (rankBox.getSize().y - rBounds.height) / 2.f - rBounds.top - 4.f);
    window.draw(rankText);

    // Username
    sf::Text nameText;
    nameText.setFont(font);
    nameText.setString(e.username);
    nameText.setCharacterSize(20);
    nameText.setFillColor(textColor());
    nameText.setPosition(rankBox.getPosition().x + rankBox.getSize().x + 16.f, y + 8.f);
    window.draw(nameText);

    // Score aligned to right
    std::ostringstream ss;
    ss << e.score;
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setString(ss.str());
    scoreText.setCharacterSize(20);
    scoreText.setFillColor(textColor());
    sf::FloatRect scoreBounds = scoreText.getLocalBounds();
    scoreText.setPosition(x + w - scoreBounds.width - 22.f, y + 8.f);
    window.draw(scoreText);
}

void LeaderboardGUI::draw() {
    // background
    window.draw(background);
    // header bar + title
    window.draw(headerBar);
    window.draw(titleText);
    window.draw(subtitleText);

    // fetch sorted entries
    auto entries = lb->getTopSorted();
    int total = (int)entries.size();

    // clamp scrollOffset
    if (scrollOffset > std::max(0, total - rowsPerPage)) 
        scrollOffset = std::max(0, total - rowsPerPage);
    if (scrollOffset < 0) scrollOffset = 0;

    // show rowsPerPage entries starting at scrollOffset
    int visible = std::min(rowsPerPage, total - scrollOffset);
    for (int i = 0; i < visible; ++i) {
        const LBEntry& e = entries[scrollOffset + i];
        int rank = scrollOffset + i + 1;
        drawRow(e, rank, i, scrollOffset + i);
    }
    
    // If empty show placeholder
    if (total == 0) {
        sf::Text emptyText;
        emptyText.setFont(font);
        emptyText.setString("No scores yet. Play to get on the leaderboard!");
        emptyText.setCharacterSize(18);
        emptyText.setFillColor(textColor());

        sf::FloatRect b = background.getGlobalBounds();
        sf::FloatRect tb = emptyText.getLocalBounds();
        emptyText.setPosition(
            b.left + (b.width - tb.width)/2.f - tb.left,
            b.top + (b.height - tb.height)/2.f - tb.top
        );

        window.draw(emptyText);
    }

    // footer
    sf::Text footer;
    footer.setFont(font);
    footer.setString("Use mouse wheel or Up/Down to scroll");
    footer.setCharacterSize(14);
    footer.setFillColor(sf::Color(
        std::clamp(theme->uiR + 40, 0, 255),
        std::clamp(theme->uiG + 40, 0, 255),
        std::clamp(theme->uiB + 40, 0, 255)
    ));
    footer.setPosition(origin.x + 12.f, origin.y + height - 28.f);
    window.draw(footer);


    // =====================================================
    // ⬇️ ADD THIS: draw the Back button last (on top)
    // =====================================================
    backButton.setFillColor(sf::Color(theme->tileR, theme->tileG, theme->tileB));

    window.draw(backButton);
    window.draw(backLabel);
}


void LeaderboardGUI::onMouseWheelScrolled(float delta) {
    // delta positive -> scroll up (show earlier ranks)
    scrollOffset -= (int)std::round(delta);
    if (scrollOffset < 0) scrollOffset = 0;
}

void LeaderboardGUI::onKeyPressed(const sf::Event::KeyEvent& key) {
    if (key.code == sf::Keyboard::Up) {
        scrollOffset = std::max(0, scrollOffset - 1);
    } else if (key.code == sf::Keyboard::Down) {
        scrollOffset = scrollOffset + 1;
    } else if (key.code == sf::Keyboard::PageUp) {
        scrollOffset = std::max(0, scrollOffset - rowsPerPage);
    } else if (key.code == sf::Keyboard::PageDown) {
        scrollOffset = scrollOffset + rowsPerPage;
    }
}
bool LeaderboardGUI::handleClick(int mouseX, int mouseY) {
    if (backButton.getGlobalBounds().contains(mouseX, mouseY)) {
        return true;   // Means: "User clicked BACK"
    }
    return false;
}
