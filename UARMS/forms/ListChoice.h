#pragma once

namespace UarmsCore {
    using namespace System;

    public ref class ListChoice
    {
    public:
        property int Key;
        property String^ Caption;

        ListChoice(int key, String^ caption)
        {
            Key = key;
            Caption = caption;
        }

        // the combo box shows this
        virtual String^ ToString() override { return Caption; }
    };
}
