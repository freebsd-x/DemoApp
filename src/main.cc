#include "xkit/widget.h"
#include "xkit/application.h"
#include "xkit/xbus_client.h"
#include "xkit/audio_player.h"
#include "xrender/font_manager.h"
#include "xrender/text_shaper.h"

#include <iostream>

using namespace fbx::xkit;
using namespace fbx::xrender;

int main() {
    std::cout << "[DemoApp] Starting 3rd-Party Application for Text Shaping & Audio Test...\n";

    FontManager::init();

    auto font_path_res = FontManager::findFontPath("sans-serif");
    if (font_path_res) {
        std::cout << "[DemoApp] Fontconfig found system font: " << font_path_res.value() << "\n";
        
        auto* face = FontManager::getFace("sans-serif");
        if (face) {
            TextShaper& shaper = TextShaper::getInstance();
            std::string text = "ffi and shaping test.";
            auto shaped = shaper.shapeText(text, face->hb_font_, face->face_id_);
            std::cout << "[DemoApp] Shaped '" << text << "' (" << text.length() << " chars) into " << shaped.size() << " glyphs.\n";
            for (size_t i = 0; i < shaped.size(); ++i) {
                std::cout << "  Glyph " << i << ": index=" << shaped[i].glyph_index_
                          << " advance_x=" << shaped[i].x_advance_ << "\n";
            }
        } else {
            std::cerr << "[DemoApp] Failed to load font face.\n";
        }
    } else {
        std::cerr << "[DemoApp] Fontconfig failed to find font.\n";
    }

    FontManager::cleanup();

    auto text_input = std::make_shared<TextInputWidget>("");
    text_input->setPlaceholder("Type or Paste here...");
    auto root = std::make_shared<FlexColumn>(std::vector<std::shared_ptr<Widget>>{
        text_input
    });
    root->setPadding(50);
    
    return XApplication::Run(root, "/tmp/freebsdx.sock", false, false, [](XBusClient& xbus) {
        std::cout << "[DemoApp] Connected to XBus. Testing Audio Player...\n";
        static AudioPlayer player(xbus);
        
        auto res = player.playTone(440.0f, 2.0f); // 440Hz for 2 seconds
        if (res) {
            std::cout << "[DemoApp] Successfully sent audio stream request to Audio Broker.\n";
        } else {
            std::cerr << "[DemoApp] Failed to play tone: " << res.error().message() << "\n";
        }
    });
}
