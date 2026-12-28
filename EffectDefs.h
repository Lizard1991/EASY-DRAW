#pragma once
#include <juce_core/juce_core.h>

// Lista provisional de nueve efectos. Se reemplaza cuando se confirme la lista definitiva.
namespace EasyDraw
{
    struct EffectInfo
    {
        const char* id;     // identificador interno, estable para guardar presets
        const char* label;  // texto mostrado en la interfaz
    };

    inline constexpr std::array<EffectInfo, 9> effects {{
        { "fx1", "THROW"   },
        { "fx2", "REVERSE" },
        { "fx3", "FX 3"    },
        { "fx4", "FX 4"    },
        { "fx5", "FX 5"    },
        { "fx6", "FX 6"    },
        { "fx7", "FX 7"    },
        { "fx8", "FX 8"    },
        { "fx9", "FX 9"    }
    }};

    // Paleta: amarillo y negro con acentos verde menta
    namespace Colours
    {
        inline const juce::Colour background { 0xff0b0b0d };
        inline const juce::Colour panel      { 0xff17171b };
        inline const juce::Colour accent     { 0xffffd600 };
        inline const juce::Colour mint       { 0xff3ff5b0 };
        inline const juce::Colour text       { 0xfff2f2f2 };
        inline const juce::Colour textDim    { 0xff9a9a9a };
    }
}
