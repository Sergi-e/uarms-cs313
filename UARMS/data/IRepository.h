#pragma once

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;

    // every table repository follows this
    generic<typename T>
    public interface class IRepository
    {
        List<T>^ fetchAll();
        List<T>^ fetchPage(int offset, int size);
        int countAll();
        T fetchById(int key);
        int insert(T item);
        bool update(T item);
        bool remove(int key);
    };
}
