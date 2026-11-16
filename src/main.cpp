#include <exception>
#include <string>

#include <Siv3D.hpp>

#include "algorithm/hyperparameter.hpp"
#include "core/canvas_model.hpp"
#include "core/polygon.hpp"
#include "ui/ui_manager.hpp"
#include "utils/config.hpp"


void Main() {
    const std::string config_path = "../assets/config.json";
    try {
        Config::LoadConfig(config_path);
    } catch (const std::exception& e) {
        System::MessageBoxOK(Unicode::FromUTF8(e.what()), U"Configuration Error");
        return;
    }

    CanvasModel &model = CanvasModel::Get();
    UIManager ui(model);
    
    Hyperparameter::LoadFromConfig();
    model.GetRngOpt().seed(Config::GetSeed0());
    model.GetRngShapeGen().seed(Config::GetSeed1());

    while (System::Update()) {
        ui.SetMouseInfo(Cursor::Pos(), Mouse::Wheel());

        ui.CreateUI();

        ui.Operations();
    }
    
}
