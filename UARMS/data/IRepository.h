#pragma once

namespace UarmsCore {
    using namespace System;
    using namespace System::Collections::Generic;

    // one contract for every table, so a form never needs to know which repository it holds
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