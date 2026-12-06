#pragma once
#using <System.Drawing.dll>

namespace UarmsCore {
    using namespace System;
    using namespace System::IO;

    public ref class PhotoStore abstract sealed
    {
    private:
        static String^ folderPath()
        {
            return Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "photos");
        }

    public:
        // returns the stored file name, which is what the database keeps
        static String^ saveCopy(String^ sourcePath)
        {
            Directory::CreateDirectory(folderPath());
            String^ storedName = Guid::NewGuid().ToString("N")
                + Path::GetExtension(sourcePath)->ToLowerInvariant();
            File::Copy(sourcePath, Path::Combine(folderPath(), storedName));
            return storedName;
        }

        // read the bytes first so the file isn't locked while it is on screen
        static System::Drawing::Image^ load(String^ fileName)
        {
            if (String::IsNullOrEmpty(fileName)) return nullptr;
            String^ fullPath = Path::Combine(folderPath(), fileName);
            if (!File::Exists(fullPath)) return nullptr;
            array<Byte>^ bytes = File::ReadAllBytes(fullPath);
            return System::Drawing::Image::FromStream(gcnew MemoryStream(bytes));
        }
    };
}s