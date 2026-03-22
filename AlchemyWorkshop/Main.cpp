#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe 
{
public:
    std::string potionName;
    std::vector<std::string> ingredients; // 단일 재료에서 재료 '목록'으로 변경

    // 생성자: 재료 목록을 받아 초기화하도록 수정
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name), ingredients(ingredients) 
    {
    }
};

// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop 
{
private:
    std::vector<PotionRecipe> recipes;

public:
    // addRecipe 메서드: 재료 목록(vector)을 매개변수로 받도록 수정
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        recipes.push_back(PotionRecipe(name, ingredients));
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }

    // 모든 레시피 출력 메서드
    void displayAllRecipes() const 
    {
        if (recipes.empty()) 
        {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (size_t i = 0; i < recipes.size(); ++i) 
        {
            std::cout << "- 물약 이름: " << recipes[i].potionName << std::endl;
            std::cout << "  > 필요 재료: ";

            // 재료 목록을 순회하며 출력
            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j)
            {
                std::cout << recipes[i].ingredients[j];
                // 마지막 재료가 아니면 쉼표로 구분
                if (j < recipes[i].ingredients.size() - 1) 
                {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
        std::cout << "---------------------------\n";
    }
    void searchPotion() //물약 이름으로 검색 find_if
    {
        //물약 이름 입력
        std::string pnamevalue;
        std::cout << "물약 이름: ";
        std::cin >> pnamevalue; 

        //레시피 목록이 비어있으면 비어있음 출력 후 종료
        if (recipes.empty())
        {
            std::cout << std::endl << "레시피 목록이 비어있습니다!" << std::endl;
            return;
        }
        
        //find_if 사용해 begin 부터 end 까지의 범위 하나씩 검사하며 조건에 맞는 첫 번째 레시피 찾기
        //find_if 의 반환값이 반복자(iterator)라서 auto로 받음
        //it이 recipes.end() 와 같은지 비교해서 찾았는지 못 찾았는지 판단
        auto it = std::find_if(recipes.begin(), recipes.end(), [&](const PotionRecipe& recipe)
            {
                //[&] (...) : 람다 함수. recipes 안 PotionRecipe를 하나씩 검사하기 위한 조건식
                //[&] : -> 함수 바깥에 있는 변수를 참조로 캡처. pnamevalue를 람다 안에서 사용할 수 있게 함
                //(const PotionRecipe& recipe) : -> recipes 안 들어있는 원소를 recipe라는 이름으로 하나씩 받아 검사


                //현재 recipe의 이름이 입력값과 같으면 true 반환
                //true이면 find_if가 반복자(it)로 반환하고 종료
                //없으면 recipes.end() 반환
                return recipe.potionName == pnamevalue;
            });

        //it이 recipes.end() 가 아닐 경우 -> 찾은 경우
        if (it != recipes.end())
        {
            std::cout << pnamevalue << "이 포션 목록에 있습니다!" << std::endl;
            return;
        }
        //못 찾은 경우
        else
        {
            std::cout << pnamevalue << "이 포션 목록에 없습니다!" << std::endl;
        }
    }

   //void searchPotion() //물약 이름으로 검색 for문
   // {
   //     std::string ivalue;
   //     std::cout << "물약 이름: ";
   //     std::cin >> ivalue;

   //     if (recipes.empty())
   //     {
   //         std::cout << std::endl << "레시피 목록이 비어있습니다!" << std::endl;
   //         return;
   //     }
   //     
   //     for (int i = 0; i < recipes.size(); i++)
   //     {
   //         if (recipes[i].potionname == ivalue)
   //         {
   //             std::cout << std::endl << ivalue << "이 포션 목록에 있습니다!" << std::endl;
   //             return;
   //         }

   //     }

   //     std::cout << std::endl << ivalue << "이 포션 목록에 없습니다!" << std::endl;
   // }

    void searchIngredient() //재료로 검색
    {
        std::string inamevalue;
        std::cout << "재료 이름: ";
        std::cin >> inamevalue;

        if (recipes.empty())
        {
            std::cout << std::endl << "레시피 목록이 비어있습니다!" << std::endl;
            return;
        }

        bool found = false; //찾았는지 확인

        for (int i = 0; i < recipes.size(); i++)
        {
            for (int j = 0; j < recipes[i].ingredients.size(); j++)
            {
                if (recipes[i].ingredients[j] == inamevalue)
                {
                    std::cout << inamevalue << " 재료가 들어간 포션: " << recipes[i].potionName << std::endl;
                    
                    found = true;
                
                }
            }
            
        }

        if (!found)
        {
            std::cout << inamevalue << " 재료가 들어가는 포션이 없습니다!" << std::endl;
        }
        
    }

 
};

int main()
{
    AlchemyWorkshop myWorkshop;
    std::string ivalue;

    while (true) 
    {
        std::cout << "⚗️ 연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 종료" << std::endl;
        std::cout << "4. 물약 이름으로 검색" << std::endl;
        std::cout << "5. 재료로 검색" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail()) 
        {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            // 여러 재료를 입력받기 위한 로직
            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;

            while (true) 
            {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);

                // 사용자가 '끝'을 입력하면 재료 입력 종료
                if (ingredient == "끝") 
                {
                    break;
                }
                ingredients_input.push_back(ingredient);
            }

            // 입력받은 재료가 하나 이상 있을 때만 레시피 추가
            if (!ingredients_input.empty()) 
            {
                myWorkshop.addRecipe(name, ingredients_input);
            }
            else 
            {
                std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
            }

        }
        else if (choice == 2) 
        {
            myWorkshop.displayAllRecipes();

        }
        else if (choice == 3) 
        {
            std::cout << "공방 문을 닫습니다..." << std::endl;
            break;

        }
        else if(choice == 4)
        {   //물약 이름으로 검색
            
            myWorkshop.searchPotion();
    
        }
        else if (choice == 5)
        {   //재료로 검색 

            myWorkshop.searchIngredient();
            
        }
        else 
        {
            std::cout << "잘못된 선택입니다. 다시 시도하세요." << std::endl;
        }
    }

    return 0;
}