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

        // the dropdown shows whatever ToString gives
        virtual String^ ToString() override { return Caption; }
    };
}