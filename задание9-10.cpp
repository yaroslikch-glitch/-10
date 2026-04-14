#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

enum Style { ROCK, JAZZ, BLUES, TECHNO, POP, HIPHOP };

struct Track {
    char name[80];
    int durationSec;
};

struct Album {
    char title[80];
    char artist[80];
    Style style;
    int year;
    int durationMin;
    double price;
    int popularity; 
    Track tracks[3]; 
};

const char* getStyleName(Style s) {
    switch (s) {
        case ROCK: return "Rock"; case JAZZ: return "Jazz";
        case BLUES: return "Blues"; case TECHNO: return "Techno";
        case POP: return "Pop"; case HIPHOP: return "Hip-Hop";
        default: return "Unknown";
    }
}

void printAlbum(const Album& a) {
    cout << "Альбом: " << a.title << " | Исполнитель: " << a.artist 
         << " | Стиль: " << getStyleName(a.style) 
         << " | Длительность: " << a.durationMin << " мин"
         << " | Поп.: " << a.popularity << endl;
}

void printAlbumArray(Album arr[], int size) {
    if (size == 0) { cout << "Массив пуст." << endl; return; }
    for (int i = 0; i < size; i++) printAlbum(arr[i]);
}


void filterJazzBlues(Album src[], int srcSize, Album dest[], int& destSize) {
    destSize = 0;
    for (int i = 0; i < srcSize; i++) {
        if (src[i].style == JAZZ || src[i].style == BLUES) {
            dest[destSize++] = src[i];
        }
    }
}

void bubbleSortByArtist(Album arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (strcmp(arr[j].artist, arr[j + 1].artist) > 0) {
                Album temp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = temp;
            }
        }
    }
}

void printSpecificAlbum(Album arr[], int size, const char* targetTitle) {
    cout << "\n[Поиск альбома: " << targetTitle << "]" << endl;
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i].title, targetTitle) == 0) {
            printAlbum(arr[i]); return;
        }
    }
    cout << "Альбом не найден." << endl;
}

void printTop5Techno(Album arr[], int size) {
    cout << "\n[Топ 5 техно альбомов]" << endl;
    Album technoArr[20];
    int technoCount = 0;
    
    for (int i = 0; i < size; i++) {
        if (arr[i].style == TECHNO) technoArr[technoCount++] = arr[i];
    }
    
    for (int i = 0; i < technoCount - 1; i++) {
        for (int j = 0; j < technoCount - i - 1; j++) {
            if (technoArr[j].popularity < technoArr[j + 1].popularity) {
                Album temp = technoArr[j]; technoArr[j] = technoArr[j + 1]; technoArr[j + 1] = temp;
            }
        }
    }
    
    int limit = (technoCount < 5) ? technoCount : 5;
    for (int i = 0; i < limit; i++) printAlbum(technoArr[i]);
}

void updateAlbumPrice(Album arr[], int size, const char* targetTitle, double newPrice) {
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i].title, targetTitle) == 0) {
            arr[i].price = newPrice;
            cout << "\n[Изменение] Цена альбома '" << targetTitle << "' стала $" << newPrice << endl;
            return;
        }
    }
}

void filterLongAlbums(Album src[], int srcSize, Album dest[], int& destSize) {
    destSize = 0;
    for (int i = 0; i < srcSize; i++) {
        if (src[i].durationMin > 40) dest[destSize++] = src[i];
    }
}

void filterAndPrintWrapper(Album src[], int srcSize, Album dest[], int& destSize) {
    cout << "\n[Оберточная функция: Альбомы длиннее 40 минут]" << endl;
    filterLongAlbums(src, srcSize, dest, destSize);
    printAlbumArray(dest, destSize);
}

// void createDummyTextFile() {
//     ofstream fout("updates.txt"); 
//     if (fout.is_open()) {
//         fout << "Bandana 999999\n";
//         fout << "Hellboy 888888\n";
//         fout << "17 777777\n";
//         fout.close(); 
//     }
// }

void updatePopFromTxt(Album arr[], int size, const char* filename) {
    ifstream fin(filename); 
    if (fin.is_open()) {
        char tempTitle[80];
        int newPop;
        while (fin >> tempTitle >> newPop) {
            for (int i = 0; i < size; i++) {
                if (strcmp(arr[i].title, tempTitle) == 0) {
                    arr[i].popularity = newPop;
                    cout << " -> Популярность '" << arr[i].title << "' обновлена из файла: " << newPop << endl;
                }
            }
        }
        fin.close(); 
    } else {
        cout << "Файл " << filename << " не найден!" << endl;
    }
}

void writeToBin(Album arr[], int size, const char* filename) {
    ofstream out(filename, ios::binary | ios::out);
    if (out.is_open()) {
        for (int i = 0; i < size; i++) {
            out.write((char*)&arr[i], sizeof(arr[i]));
        }
        out.close(); 
        cout << " -> База успешно записана в бинарник: " << filename << endl;
    }
}

void readFromBin(Album dest[], int size, const char* filename) {
    ifstream in(filename, ios::binary | ios::in);
    if (in.is_open()) {
        for (int i = 0; i < size; i++) {
            in.read((char*)&dest[i], sizeof(dest[i]));
            if (!in.eof()) {
                printAlbum(dest[i]);
            }
        }
        in.close(); 
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    Album db[20] = {

        {"17", "XXXTentacion", HIPHOP, 2017, 22, 9.99, 1000, {{"Jocelyn_Flores", 119}, {"Depression", 146}, {"Fuck_Love", 146}}},
        {"Skins", "XXXTentacion", HIPHOP, 2018, 19, 11.99, 2000, {{"Guardian_angel", 104}, {"Train_food", 164}, {"STARING", 85}}},
        {"Hellboy", "Lil_Peep", HIPHOP, 2016, 46, 0.00, 4000, {{"hellboy", 175}, {"drive_by", 175}, {"OMFG", 197}}},
        {"Crybaby", "Lil_Peep", HIPHOP, 2016, 42, 5.00, 3500, {{"crybaby", 246}, {"white_tee", 132}, {"", 0}}},
        {"COWYS_Pt2", "Lil_Peep", HIPHOP, 2018, 44, 11.99, 4500, {{"Broken_Smile", 280}, {"Runaway", 192}, {"Life", 207}}},
        {"Bandana", "Kizaru", HIPHOP, 2021, 41, 15.00, 8000, {{"Bandana", 135}, {"Slipknot", 150}, {"Zerkalo", 180}}},
        {"Karmageddon", "Kizaru", HIPHOP, 2019, 47, 12.50, 7500, {{"Money_Long", 165}, {"Dejavu", 190}, {"Karmageddon", 210}}},
        {"Ice", "Icegergert", HIPHOP, 2023, 35, 10.00, 1000, {{"Intro", 120}, {"Ice_Ice", 180}, {"Cold", 150}}},

        {"Kind_of_Blue", "Miles_Davis", JAZZ, 1959, 45, 15.99, 9500, {{"So_What", 544}, {"Freddie", 589}, {"Blue", 327}}},
        {"Blue_Train", "John_Coltrane", JAZZ, 1958, 42, 16.00, 7800, {{"Blue_Train", 624}, {"Moment", 548}, {"", 0}}},
        {"Time_Out", "Dave_Brubeck", JAZZ, 1959, 38, 14.50, 8900, {{"Take_Five", 324}, {"Rondo", 404}, {"", 0}}},

        {"Texas_Flood", "Stevie_Ray", BLUES, 1983, 39, 12.50, 8200, {{"Love_Struck", 144}, {"Pride", 220}, {"", 0}}},
        {"Lucille", "BB_King", BLUES, 1968, 34, 10.99, 6500, {{"Lucille", 600}, {"You_Move_Me", 155}, {"", 0}}},
        {"Hard_Again", "Muddy_Waters", BLUES, 1977, 44, 11.50, 6000, {{"Mannish_Boy", 320}, {"Bus_Driver", 190}, {"", 0}}},

        {"Discovery", "Daft_Punk", TECHNO, 2001, 60, 14.99, 12000, {{"One_More_Time", 320}, {"Aerodynamic", 207}, {"", 0}}},
        {"Homework", "Daft_Punk", TECHNO, 1997, 73, 13.99, 9800, {{"Da_Funk", 328}, {"Around_World", 429}, {"", 0}}},
        {"Fat_of_the_Land", "The_Prodigy", TECHNO, 1997, 56, 11.99, 11500, {{"Smack_My", 342}, {"Breathe", 335}, {"", 0}}},
        {"Play", "Moby", TECHNO, 1999, 63, 12.99, 10500, {{"Porcelain", 241}, {"Natural", 253}, {"", 0}}},
        {"Dig_Your_Hole", "Chemical_Bros", TECHNO, 1997, 63, 11.50, 9900, {{"Block_Rockin", 314}, {"Setting", 329}, {"", 0}}},
        {"Vegas", "Crystal_Method", TECHNO, 1997, 62, 10.99, 8500, {{"Trip_Like_I_Do", 454}, {"Busy_Child", 445}, {"", 0}}}
    };

    Album jazzBluesDB[20];
    int jazzBluesCount = 0;
    Album longAlbumsDB[20];
    int longAlbumsCount = 0;

    cout << "==========================================\n";
    cout << "            ЗАНЯТИЕ 9 (СТРУКТУРЫ)\n";
    cout << "==========================================\n";

    filterJazzBlues(db, 20, jazzBluesDB, jazzBluesCount);
    bubbleSortByArtist(jazzBluesDB, jazzBluesCount);
    cout << "\n[Отсортированный массив Джаз/Блюз]" << endl;
    printAlbumArray(jazzBluesDB, jazzBluesCount);

    printSpecificAlbum(db, 20, "Bandana");
    printTop5Techno(db, 20);
    updateAlbumPrice(db, 20, "Hellboy", 4.99);
    filterAndPrintWrapper(db, 20, longAlbumsDB, longAlbumsCount);

    cout << "\n\n==========================================\n";
    cout << "            ЗАНЯТИЕ 10 (ФАЙЛЫ)\n";
    cout << "==========================================\n";

    // createDummyTextFile();

    cout << "\n[Чтение текстового файла updates.txt]" << endl;
    updatePopFromTxt(db, 20, "updates.txt");

    cout << "\n[Запись в бинарный файл]" << endl;
    writeToBin(db, 20, "rap_base.dat");

    cout << "\n[Чтение из бинарного файла rap_base.dat]" << endl;
    Album db_recovered[20];
    readFromBin(db_recovered, 20, "rap_base.dat");

    return 0;
}