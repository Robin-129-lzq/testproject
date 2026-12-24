#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <ctime>
using namespace std;

struct Pet
{
    string name;
    int hunger;
    int energy;
    int mood;
    bool created;
};

int limitValue(int value)
{
    if (value < 0)
    {
        return 0;
    }
    if (value > 100)
    {
        return 100;
    }
    return value;
}

string getTime()
{
    time_t now = time(0);
    tm localTime;
    localtime_s(&localTime, &now);

    stringstream ss;
    ss << localTime.tm_year + 1900 << "-"
       << localTime.tm_mon + 1 << "-"
       << localTime.tm_mday << " "
       << localTime.tm_hour << ":"
       << localTime.tm_min << ":"
       << localTime.tm_sec;

    return ss.str();
}

void savePet(const Pet& pet)
{
    if (!pet.created)
    {
        return;
    }

    ofstream file("pet.txt");
    if (!file)
    {
        cout << "保存失败，请检查程序文件夹是否有写入权限。" << endl;
        return;
    }

    file << pet.name << endl;
    file << pet.hunger << endl;
    file << pet.energy << endl;
    file << pet.mood << endl;
    file.close();
}

bool loadPet(Pet& pet)
{
    ifstream file("pet.txt");
    if (!file)
    {
        return false;
    }

    string name;
    int hunger, energy, mood;

    if (!getline(file, name) ||
        !(file >> hunger >> energy >> mood))
    {
        file.close();
        return false;
    }

    if (name.empty() || hunger < 0 || hunger > 100 ||
        energy < 0 || energy > 100 || mood < 0 || mood > 100)
    {
        file.close();
        return false;
    }

    pet.name = name;
    pet.hunger = hunger;
    pet.energy = energy;
    pet.mood = mood;
    pet.created = true;

    file.close();
    return true;
}

void writeRecord(const string& action, const string& reason, const Pet& pet)
{
    ofstream file("records.txt", ios::app);
    if (!file)
    {
        cout << "行为记录文件打开失败，本次记录未保存。" << endl;
        return;
    }

    file << getTime() << " | "
         << pet.name << " | "
         << action << " | "
         << reason << " | "
         << "饥饿值:" << pet.hunger << " "
         << "精力值:" << pet.energy << " "
         << "心情值:" << pet.mood << endl;

    file.close();
}

void showStatus(const Pet& pet)
{
    if (!pet.created)
    {
        cout << "当前还没有宠物，请先创建宠物。" << endl;
        return;
    }

    cout << "\n========== 宠物状态 ==========" << endl;
    cout << "名字：" << pet.name << endl;
    cout << "饥饿值：" << pet.hunger << "（数值越高越饿）" << endl;
    cout << "精力值：" << pet.energy << endl;
    cout << "心情值：" << pet.mood << endl;
    cout << "==============================" << endl;
}

void createPet(Pet& pet)
{
    string name;

    cout << "请输入宠物名字：";
    getline(cin, name);

    if (name.empty())
    {
        cout << "名字不能为空，创建失败。" << endl;
        return;
    }

    if (pet.created && name == pet.name)
    {
        cout << "这只宠物已经存在，没有重复创建。" << endl;
        return;
    }

    pet.name = name;
    pet.hunger = 20;
    pet.energy = 80;
    pet.mood = 70;
    pet.created = true;

    savePet(pet);
    writeRecord("创建宠物", "宠物初始状态", pet);

    cout << "创建成功！" << endl;
    showStatus(pet);
}

void chooseBehavior(Pet& pet)
{
    string behavior;
    string reason;

    if (pet.hunger >= 80)
    {
        behavior = "进食";
        reason = "饥饿值达到80或以上，优先满足进食需求";
    }
    else if (pet.energy <= 20)
    {
        behavior = "睡眠";
        reason = "精力值低于或等于20，需要休息";
    }
    else if (pet.mood <= 35)
    {
        behavior = "玩耍";
        reason = "心情值低于或等于35，需要通过玩耍改善心情";
    }
    else
    {
        behavior = "空闲";
        reason = "各项属性处于正常范围";
    }

    cout << "\n宠物当前行为：" << behavior << endl;
    cout << "触发原因：" << reason << endl;

    if (behavior == "进食")
    {
        pet.hunger = limitValue(pet.hunger - 10);
        pet.mood = limitValue(pet.mood + 2);
    }
    else if (behavior == "睡眠")
    {
        pet.energy = limitValue(pet.energy + 10);
    }
    else if (behavior == "玩耍")
    {
        pet.mood = limitValue(pet.mood + 10);
        pet.energy = limitValue(pet.energy - 5);
    }

    writeRecord("自动行为：" + behavior, reason, pet);
}

void updateAfterAction(Pet& pet)
{
    pet.hunger = limitValue(pet.hunger + 5);
    pet.energy = limitValue(pet.energy - 3);
    pet.mood = limitValue(pet.mood - 2);

    chooseBehavior(pet);
    savePet(pet);
}

void feedPet(Pet& pet)
{
    pet.hunger = limitValue(pet.hunger - 25);
    pet.energy = limitValue(pet.energy + 5);
    pet.mood = limitValue(pet.mood + 5);

    cout << "你给 " << pet.name << " 喂了食物。" << endl;
    writeRecord("喂食", "饥饿值下降，精力和心情略有增加", pet);
    updateAfterAction(pet);
    showStatus(pet);
}

void playWithPet(Pet& pet)
{
    pet.hunger = limitValue(pet.hunger + 10);
    pet.energy = limitValue(pet.energy - 20);
    pet.mood = limitValue(pet.mood + 20);

    cout << "你和 " << pet.name << " 玩了一会儿。" << endl;
    writeRecord("玩耍", "心情值增加，但消耗了精力并增加饥饿值", pet);
    updateAfterAction(pet);
    showStatus(pet);
}

void restPet(Pet& pet)
{
    pet.hunger = limitValue(pet.hunger + 5);
    pet.energy = limitValue(pet.energy + 25);
    pet.mood = limitValue(pet.mood + 5);

    cout << pet.name << " 正在休息。" << endl;
    writeRecord("休息", "精力值和心情值增加", pet);
    updateAfterAction(pet);
    showStatus(pet);
}

int getChoice()
{
    string line;
    int choice;
    stringstream ss;

    getline(cin, line);
    ss << line;

    if (!(ss >> choice))
    {
        return -1;
    }

    ss >> ws;
    if (!ss.eof())
    {
        return -1;
    }

    return choice;
}

void showMenu()
{
    cout << "\n========== 虚拟宠物系统 ==========" << endl;
    cout << "1. 创建宠物" << endl;
    cout << "2. 喂食" << endl;
    cout << "3. 玩耍" << endl;
    cout << "4. 休息" << endl;
    cout << "5. 查看状态" << endl;
    cout << "0. 保存并退出" << endl;
    cout << "请选择操作：";
}

int main()
{
    Pet pet;
    pet.name = "";
    pet.hunger = 0;
    pet.energy = 0;
    pet.mood = 0;
    pet.created = false;

    if (loadPet(pet))
    {
        cout << "已读取之前保存的宠物数据。" << endl;
        showStatus(pet);
    }
    else
    {
        cout << "没有找到有效的宠物存档，请创建一只新宠物。" << endl;
    }

    while (true)
    {
        showMenu();
        int choice = getChoice();

        if (choice == 1)
        {
            createPet(pet);
        }
        else if (choice == 2)
        {
            if (pet.created)
            {
                feedPet(pet);
            }
            else
            {
                cout << "请先创建宠物。" << endl;
            }
        }
        else if (choice == 3)
        {
            if (pet.created)
            {
                playWithPet(pet);
            }
            else
            {
                cout << "请先创建宠物。" << endl;
            }
        }
        else if (choice == 4)
        {
            if (pet.created)
            {
                restPet(pet);
            }
            else
            {
                cout << "请先创建宠物。" << endl;
            }
        }
        else if (choice == 5)
        {
            showStatus(pet);
        }
        else if (choice == 0)
        {
            savePet(pet);
            cout << "宠物数据已保存，欢迎下次再来！" << endl;
            break;
        }
        else
        {
            cout << "输入无效，请输入菜单中的数字。" << endl;
        }
    }

    return 0;
}
