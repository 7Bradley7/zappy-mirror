/*
** EPITECH PROJECT, 2024
** B-YEP-400-PAR-4-1-zappy-cheryne.benali
** File description:
** Menu
*/

#include "Menu.hpp"

void Menu::loadFullMenu() {
    InitAudioDevice();
    load_start_menu();
    loadMusic();
    playMusic();
}

const std::string Menu::get_host() {
    return(textInput.text);
}

const std::string Menu::get_port() {
    return(textInputports.text);
}

std::string Menu::get_state() {
    return state_game;
}

void Menu::handleFullMenu() {
    UpdateMusicStream(backgroundMusic);
    BeginDrawing();
    ClearBackground(RAYWHITE);
    drawFullMenu();
    if (changement != "options") {
        draw_menu_princ();
    }
    if (changement == "start") {
        handleMenuStart();
    } else if (changement == "host") {
        handleMenuHost();
    } else if (changement == "ports") {
        handleMenuPorts();        
    } else if (changement == "options") {
        handleMenuOptions();
    } else if (changement == "okay") {
        state_game = "start";
    }
     EndDrawing();
}

char Menu::QWERTYToAZERTY(int key) {
    switch (key) {
        case KEY_Q: return 'a';
        case KEY_W: return 'z';
        case KEY_A: return 'q';
        case KEY_Z: return 'w';
        case KEY_M: return ',';
        case KEY_COMMA: return 'm';
        case KEY_SEMICOLON: return 'm';
        case KEY_LEFT_BRACKET: return '^';
        case KEY_KP_DECIMAL: return '.';
        case KEY_KP_0: return '0';
        case KEY_KP_1: return '1';
        case KEY_KP_2: return '2';
        case KEY_KP_3: return '3';
        case KEY_KP_4: return '4';
        case KEY_KP_5: return '5';
        case KEY_KP_6: return '6';
        case KEY_KP_7: return '7';
        case KEY_KP_8: return '8';
        case KEY_KP_9: return '9';
        default: return (char)key;
    }
}

void Menu::UpdateTextInput(Textt& input) {
    int key = GetKeyPressed();
    while (key > 0) {
        char mappedKey = QWERTYToAZERTY(key);
    if ((mappedKey >= 32) && (mappedKey <= 125) && !IsKeyPressed(KEY_ENTER)) {
            PlaySound(menuTypingEffect);
        input.text += mappedKey;
    }
    key = GetKeyPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE)) {
            PlaySound(menuTypingEffect);
        if (input.text.length() > 0) {
            input.text.pop_back();
        }
    }
}

void Menu::drawFullMenu() {
    for (const auto& pair : all_sprite) {
        auto sprite = pair.second;
        DrawTextureEx(sprite.texture, { sprite.position.x, sprite.position.y}, 0, sprite.scale, WHITE);
    }
}

void Menu::DrawTextInput(const Textt& input) {
    DrawRectangleRec(input.rect, { 0, 0, 0, 0 });
    input.DrawText();

}

void Menu::draw_menu_princ() {
    for (const auto& pair : all_button) {
        auto button = pair.second;
        button.DrawButton();
    }
    for (const auto& pair : all_text) {
        auto text = pair.second;
        text.DrawText();
    }
    DrawTextInput(textInput);
    DrawTextInput(textInputports);
}

void Menu::handleMenuOptions() {
    Button &button = getButton("options");
    button.pressed = true;
    if (IsKeyPressed(KEY_ENTER)) {
        button.pressed = false;
        changement = "start";
    }
    for (const auto& pair : option_text) {
        auto text = pair.second;
        text.DrawText();
    }
    handle_volume();
}

void Menu::handleMenuHost() {
    Button &button = getButton("host");
    button.pressed = true;
    if (IsKeyPressed(KEY_ENTER)) {
    button.pressed = false;
        changement = "start";
            PlaySound(menuAEffect);
    }
    UpdateTextInput(textInput);
}

void Menu::handleMenuPorts() {
    Button &button = getButton("ports");
    button.pressed = true;
    if (IsKeyPressed(KEY_ENTER)) {
        button.pressed = false;
        changement = "start";
        PlaySound(menuAEffect);
    }
    UpdateTextInput(textInputports);
}

 void Menu::handleMenuStart() {
    selectionPoint = {x * 1.0f, y * 1.0f};
    if (IsKeyPressed(KEY_UP)) {
        if (x <= 530) {
            y -= 200;
        if (y < 370) y = 370;
            } else {
            y -= 620;
        if (y < 180) y = 180;
        }
        selectionPoint = {x * 1.0f, y * 1.0f};
            PlaySound(menuSelectionEffect);
    } else if (IsKeyPressed(KEY_DOWN)) {
        if (x <= 530) {
            y += 200;
        if (y > 770) y = 770;
        } else {
            y += 620;
        if (y > 800) y = 800;
        }
        selectionPoint = {x * 1.0f, y * 1.0f};
            PlaySound(menuSelectionEffect);
    }  else if (IsKeyPressed(KEY_RIGHT)) {
        x += 820;
        y = 180;
        if (x > 1350) x = 1350;
        selectionPoint = {x * 1.0f, y * 1.0f};
        PlaySound(menuSelectionEffect);
    } else if (IsKeyPressed(KEY_LEFT)) {
        x -= 820;
        y = 370;
        if (x < 530) x = 530;
        selectionPoint = {x * 1.0f, y * 1.0f};
        PlaySound(menuSelectionEffect);
    }
    for (auto& button : all_button) {
        button.second.hovered = CheckCollisionPointRec(selectionPoint, button.second.rect);
    }
    if (IsKeyPressed(KEY_ENTER)) {
        PlaySound(menuAEffect);
        for (auto& rectangle : all_button) {
            if (rectangle.second.hovered == true) {
                changement = rectangle.first;
            }
        }
    }
}

 void Menu::handle_volume() {
    UpdateVolumeSlider(slider1);
    DrawVolumeSlider(slider1);
    float volume = CalculateVolume(slider1, 0, 10);
    SetMusicVolume(backgroundMusic, volume);

    UpdateVolumeSlider(slider2);
    DrawVolumeSlider(slider2);
    float volume_effect = CalculateVolume(slider2, 0, 10);
    SetSoundVolume(menuAEffect, volume_effect);
    SetSoundVolume(menuEchapEffect, volume_effect);
    SetSoundVolume(menuSelectionEffect, volume_effect);
    SetSoundVolume(menuTypingEffect, volume_effect);
}

void Menu::UpdateVolumeSlider(VolumeSlider& slider) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) &&
    CheckCollisionPointCircle(GetMousePosition(), slider.knobPos, slider.knobRadius)) {
        slider.knobClicked = true;
    }

    if (slider.knobClicked) {
        slider.knobPos.x = GetMouseX() - slider.knobRadius;
        if (slider.knobPos.x < slider.track.x)
            slider.knobPos.x = slider.track.x;
        if (slider.knobPos.x > slider.track.x + slider.track.width)
            slider.knobPos.x = slider.track.x + slider.track.width;
    }

    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        slider.knobClicked = false;
    }
}

void Menu::DrawVolumeSlider(VolumeSlider slider) {
    DrawRectangleRec(slider.track, slider.color);
    DrawCircleV(slider.knobPos, slider.knobRadius, RED);
}

float Menu::CalculateVolume(const VolumeSlider& slider, float minVolume, float maxVolume) {
    float relativePosition = (slider.knobPos.x - slider.track.x) / slider.track.width;
    float volume = minVolume + (maxVolume - minVolume) * relativePosition;
    return volume;
}

void Menu::load_start_menu() {
    load_font();
    load_sprite();
    load_text();
    load_button();
}

 void Menu::load_button() {
        Sprite arrow;
        Texture2D texture_arrow = LoadTexture("./ressources/png/arrow.png");
        arrow.texture = texture_arrow;
        arrow.position = {400.0f, 40.0f };
        arrow.scale = 2.8f;

        Color transparent = { 0, 0, 0, 0 };
        Color beige = {245, 245, 220, 255};
        Font buttonFont = LoadFont("./ressources/font/VeniteAdoremusStraight-Yzo6v.ttf");
        Button button1(530, 370, 300, 100, buttonFont, transparent, beige, "host", 50, arrow);
        Button button2(530, 570, 300, 100, buttonFont, transparent, beige, "ports", 50, arrow);
        Button button3(530, 770, 300, 100,buttonFont, transparent, beige, "options", 50, arrow);

        Sprite sprite;
        Texture2D texture = LoadTexture("./ressources/png/okay_default.png");
        sprite.texture = texture;
        sprite.position = {400.0f, 40.0f };
        sprite.scale = 10.8f;
        
        Sprite sprite2;
        Texture2D texture2 = LoadTexture("./ressources/png/okay.png");
        sprite2.texture = texture2;
        sprite2.position = {400.0f, 40.0f };
        sprite2.scale = 10.8f;

        Button button4 (1350, 800, 100, 100, buttonFont, transparent, 50, sprite, sprite2);

        Sprite sprite3;
        Texture2D texture3 = LoadTexture("./ressources/png/black-number-text-drawing-and-white.png");
        sprite3.texture = texture3;
        sprite3.position = {400.0f, 40.0f };
        sprite3.scale = 0.15f;
        
        Sprite sprite4;
        Texture2D texture4 = LoadTexture("./ressources/png/QuestionMark_hover.png");
        sprite4.texture = texture4;
        sprite4.position = {400.0f, 40.0f };
        sprite4.scale = 0.15f;

        Button button5(1350, 180, 100, 100, buttonFont, transparent, 50, sprite3, sprite4);

        all_button.push_back({"host", button1});
        all_button.push_back({"ports", button2});
        all_button.push_back({"options", button3});
        all_button.push_back({"okay", button4});
        all_button.push_back({"help", button5});

        slider1 = VolumeSlider(700, 400, 200, 10, BLACK, 10);
        slider2 = VolumeSlider(1100, 400, 200, 10, BLACK, 10);
    }

void Menu::loadMusic() {
    backgroundMusic = LoadMusicStream("./ressources/music/bg.mp3");
    float volume = CalculateVolume(slider1, 0, 10);
    SetMusicVolume(backgroundMusic, volume);
    
    menuSelectionEffect = LoadSound("./ressources/music/Menu-Selection-Sound-Effect.ogg");
    SetSoundVolume(menuSelectionEffect, 5.0f);

    menuAEffect = LoadSound("./ressources/music/Pokemon-_A-Button_-sound-effects.ogg");
    SetSoundVolume(menuAEffect, 1.0f);

    menuEchapEffect = LoadSound("./ressources/music/Sound-Effects-Button.ogg");
    SetSoundVolume(menuEchapEffect, 0.3f);

    menuTypingEffect = LoadSound("./ressources/music/mixkit-retro-arcade-casino-notification-211.wav");
    SetSoundVolume(menuTypingEffect, 1.3f);
}

void Menu::load_font() {
    Font font = LoadFont("./ressources/font/ka1.ttf");
    all_font.push_back({"ka1", font});
}


void Menu::load_sprite() {
    Sprite sprite2;
    Texture2D texture2 = LoadTexture("./ressources/png/test.png");
    sprite2.texture = texture2;
    sprite2.position = {0.0f, -100.0f }; // Use floating-point literals
    sprite2.scale = 2.5f;
    all_sprite.push_back({"mrnu_bg", sprite2});

    Sprite sprite;
    Texture2D texture = LoadTexture("./ressources/png/1.png");
    sprite.texture = texture;
    sprite.position = {400.0f, 40.0f }; // Use floating-point literals
    sprite.scale = 1.8f;
    all_sprite.push_back({"mrnu_page", sprite});
}

void Menu::load_text() {
    Color color = {51, 0, 51, 255};
    const char *str = "./ressources/font/VeniteAdoremusStraight-Yzo6v.ttf";
    Textt text(640, 220, 0, 0, color, "./ressources/font/VeniteAdoremusStraight-Yzo6v.ttf", 70, "principal menu");
    all_text.push_back({"principal menu", text});

    Textt text_option1(700, 300, 200, 30, BLACK, str, 40, "Music");
    Textt text_option2(1100, 300, 200, 30, BLACK, str, 40, "Effect");

    option_text.push_back({"option_Music", text_option1});
    option_text.push_back({"option_Effect", text_option2});
}

void Menu::playMusic() {
    PlayMusicStream(backgroundMusic);
}

void Menu::UpdateButtonState(Button& button) {
    button.hovered = CheckCollisionPointRec(GetMousePosition(), button.rect);
}

Button& Menu::getButton(const std::string& name) {
    for (auto& pair : all_button) {
        if (pair.first == name) {
            return pair.second;
        }
    }
    return all_button.begin()->second;
}