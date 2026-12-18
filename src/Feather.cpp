/*
 * Copyright (c) 2026 ThorVG project. All rights reserved.

 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.

 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <cmath>
#include "Example.h"

/************************************************************************/
/* ThorVG Drawing Contents                                              */
/************************************************************************/

struct UserExample : tvgexam::Example
{
    using tvgexam::Example::Example;

    tvg::Scene* scenes[4]{};
    float radius = 0.0f;

    bool content(tvg::Canvas* canvas, const tvg::toolkit::App::Size& size) override
    {
        auto bg = tvg::Shape::gen();
        bg->appendRect(0, 0, size.w, size.h);
        bg->fill(15, 21, 37);
        canvas->add(bg);

        auto labels = tvg::Text::load(EXAMPLE_DIR "/font/PublicSans-Regular.ttf") == tvg::Result::Success;
        const char* names[] = {"Original", "Outer", "Both", "Inner"};
        auto column = size.w * 0.25f;
        radius = fminf(column / 3.0f, size.h / 4.5f);

        for (int i = 0; i < 4; ++i) {
            auto x = column * (i + 0.5f);
            auto y = size.h * 0.48f;
            auto r = radius;
            auto scene = tvg::Scene::gen();
            scenes[i] = scene;

            // The hole and the outside of the two overlapping shapes share one feather.
            auto ring = tvg::Shape::gen();
            ring->appendCircle(x - 0.25f * r, y - 0.1f * r, 0.78f * r, 0.78f * r);
            ring->appendCircle(x - 0.25f * r, y - 0.1f * r, 0.37f * r, 0.37f * r, false);
            auto gradient = tvg::LinearGradient::gen();
            gradient->linear(x - r, y - r, x + 0.4f * r, y + 0.6f * r);
            tvg::Fill::ColorStop stops[] = {{0, 255, 196, 75, 255}, {1, 247, 62, 115, 255}};
            gradient->colorStops(stops, 2);
            ring->fill(gradient);
            scene->add(ring);

            auto disc = tvg::Shape::gen();
            disc->appendCircle(x + 0.48f * r, y + 0.26f * r, 0.54f * r, 0.54f * r);
            disc->fill(40, 207, 199);
            scene->add(disc);

            // An outward feather keeps this one-pixel line at full opacity.
            auto line = tvg::Shape::gen();
            line->appendRect(roundf(x - 0.8f * r), roundf(y + 1.47f * r), roundf(1.6f * r), 1);
            line->fill(216, 231, 255);
            scene->add(line);
            canvas->add(scene);

            if (labels) {
                auto text = tvg::Text::gen();
                text->font("PublicSans-Regular");
                text->size(0.17f * r);
                text->text(names[i]);
                text->fill(216, 231, 255);
                text->align(0.5f, 0.5f);
                text->layout(column, 0.4f * r);
                text->translate(column * i, y - 1.79f * r);
                canvas->add(text);
            }
        }
        return true;
    }

    bool update(tvg::Canvas* canvas, size_t elapsed) override
    {
        tvgexam::Example::update(canvas, elapsed);
        auto width = radius * 0.34f * tvg::toolkit::progress(elapsed, 2.5f, true);

        // Keep the total transition width the same in all three scenes.
        for (int i = 1; i < 4; ++i)
            scenes[i]->add(tvg::SceneEffect::Clear);
        scenes[1]->add(tvg::SceneEffect::Feather, width);
        scenes[2]->add(tvg::SceneEffect::Feather, width * 0.5, width * 0.5);
        scenes[3]->add(tvg::SceneEffect::Feather, 0.0, width);

        canvas->update();
        return true;
    }
};

/************************************************************************/
/* Entry Point                                                          */
/************************************************************************/

int main(int argc, char** argv)
{
    auto params = tvgexam::options(argc, argv, {1120, 420});
    if (params.engine == tvg::toolkit::RenderEngine::CPU) {
        std::cout << "Run Feather with -e gl or -e wg." << std::endl;
        return 0;
    }
    return tvgexam::run(new UserExample(params), params);
}
