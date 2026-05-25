// Стек - это память для локальных переменных
void Test(){
    int hp = 100;
}
// hp - живет только внутри функции Test
// Когда функция заканчивается, hp автоматически уничтожается

// Куча - это память для объектов которые создаются вручную и могут жить дольше текущей функции
// Новый объект создается через new, удаляется через delete
// int* hp = new int (100);
// delete hp

// new int(100)
// Создает int в куче
// int* hp - хранить адрес этого числа
// delete hp; - освобождает память

#include <iostream>
using namespace std;


// Утечка памяти - ситуация, когда программа выделла память, но потеряла возможность её освободить
// Пример критической утечки памяти
void BadFunction(){
    int* hp = new int (100);
}
// Когда BadFunction закончится, указатель hp исчезнет, потому что локальный
// Но объект, созданный через new останется в куче
// То есть адрес потерян, память им занята, освободить её уже нельзя

// Висячий указатель 
// после delete hp память уже освобождена
// Но указатель все ещё хранит адрес на данную переменную в куче

// Двойной delete
// Программа упадет сразу, потому что это критическая ошибка.

struct Character{
    string name;
    int hp; 
    int damage;
};

void PrintCharacter(const Character* character){
    if (character == nullptr){
        cout << "Character is nullptr" << endl;
        return;
    }
    cout << character->name << " hp :" << character->hp << " damage " << character->damage << endl; 
}

// new[] и delete[]
// Чтобы создать или очистить память для массива

// int* damages = new int[5];
// delete[] damages

// Почему это опаснее чем vector
// С масивом через new[] мы сами отвечаем за:
// Размер, удаление, защиту от выхода за границы, правильный delete[]
// vector<int> damage;

enum ItemType{
    Weapon,
    Poisen,
    QuestItem
};

struct Item{
    string id;
    string name;
    ItemType type;
    int maxStack;
};

struct InventorySlot{
    bool isEmpty;
    Item item;
    int count;
};

void PrintSlots(const InventorySlot* slots, int size){
    if (slots == nullptr){
        cout << "Slots is nullptr" << endl;
        return;
    }
    
    for (int i = 0; i < size; ++i){
        cout << "Slot " << i << " : ";
        
        if (slots[i].isEmpty){
            cout << "empty" << endl;
        }else{
            cout << slots[i].item.name << " x" << slots[i].count << endl;
        }
    }
}


struct EventLog{
    string* lines;
    int capacity;
    int count;
};

void InitEvenLog(EventLog& log, int maxLines){
    log.lines = new string[maxLines];
    log.capacity = maxLines;
    log.count = 0;
}

void DestroyEventLog(EventLog& log){
    delete[] log.lines;
    log.lines = nullptr;
    log.capacity = 0;
    log.count = 0;
}

void Add(EventLog& log, const string& line){
    log.lines = new string[log.capacity];
    if (log.count <= log.capacity){
        log.lines[log.count + 1] = line;
    }else{
        log.lines[0] = nullptr;
        log.lines[log.count + 1] = line;
    }
}

void Print(const EventLog& log){
    for (int i = 0; i < log.count; ++i){
        cout << log.lines[i] << endl;
    }
}



int main(int argc, char* argv[])
{
    int* hp = new int (100);
    // Создаем int в куче и сохраняем адрес в указателе hp
    cout << "HP: " << *hp << endl;
    // Разыименовываем указатель и печатаем его значение 
    
    *hp = 75;
    // Меняем значение объекта в куче
    cout << "HP: " << *hp << endl;
    
    delete hp;
    // Освобождаем память, которую выделили через new
    
    hp = nullptr;
    // Обнуляем указатель, чтобы больше не показывал на освобожденную память
    
    // Создаем персонажа в куче
    Character* hero = new Character{"Oleg", 100, 25};
    
    // Передаем указатель в функцию печати 
    PrintCharacter(hero);
    
    // Возьми объект по адресу hero обратись к его полю hp
    hero->hp -= 30;
    
    PrintCharacter(hero);
    
    delete hero;
    
    hero = nullptr;
    
    PrintCharacter(hero);
    
    // Диначмический массив урона:
    int count = 5; // Количество ударов
    
    // Создаем динамический массив из 5 int в куче
    int* damages = new int[count];
    
    // Проход по индуксам массива (перебор массива) 
    for (int i = 0; i < count; i++){
        // аполняем массив значения 10, 20, 30, 40, 50
        damages[i] = (i + 1) * 10;
    }
    
    int totalDamage = 0;

    for (int i = 0; i < count; ++i){
        // Добавляет текущий урон к сумме уронов
        totalDamage += damages[i];
    }
    
    cout << totalDamage << endl;
    
    delete[] damages;
    damages = nullptr;
    
    /////////////////
    /*const int slotCount = 9;
    
    InventorySlot* slots = new InventorySlot[slotCount];
    
    for (int i = 0; i < slotCount; ++i){
        slots[i].isEmpty = true;  // по умолчанию слот пустой
        slots[i].count = 0;
    }
    
    Item potion{"potion_heal", "Healing potion", ItemType::Poisen, 6};
    
    slots[0].isEmpty = false; // Первый слот больше не пуст
    slots[0].item = potion;
    slots[0].count = 3;
    
    PrintSlots(slots, slotCount);
    
    delete[] slots;
    slots = nullptr;*/
    
    
    EventLog log;
    
    InitEvenLog(log, 5);
    
    Add(log,"Player picked up sword");
    
    Print(log);
    
    Add(log,"Player picked up pickaxe");
    Add(log,"Player picked up shovel");
    
    Print(log);
    
    DestroyEventLog(log);
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    return 0;
}

// RAIL ПЕРВЫЙ ВБРОС
// RAIL Означает ресурс захватывает в конструкторе и освобождается в декструкторе
// Объект сам убирает за собой

// Класс выделил память в конструкторе: 
//Inventorybuffer(){
//    slots = new InventorySlot[100];
//}

// И особождает в декструкторе
//~InventoryBuffer(){
//    delete slots[];
//}

// Благодаря этому пользователь класса не должен каждый раз помнить про delete[]