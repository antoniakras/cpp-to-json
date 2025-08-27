#include <string>
#include <iostream>
#include <vector>
#include <assert.h>
#include <map>
#include <cmath>

#define PROGRAM_BEGIN int main() {
#define PROGRAM_END ; std::cout<<std::endl; return 0; }
#define JSON(x) ;  newVar(#x, true) 
#define ASSIGN =
#define SET ;
#define STRING(x) newVar(x, false)
#define NUMBER(x) newVar(x, false) 
#define TRUE (mapValue = new jsonVar(true, 1))
#define FALSE (mapValue = new jsonVar(false, 1))
int* nullTmp;
#define NULL nullTmp
#define OBJECT objectVar("", 1);
#define ARRAY objectVar("", 2);
#define KEY(name) objectVar(#name, 0) = 0 ? 0
#define TYPE_OF(x) getType(#x)
#define IS_EMPTY(x) isEmpty(#x)
#define SIZE_OF(x) mySize(#x)
#define HAS_KEY(x,y) hasKey(#x,y)
#define PRINT ; std::cout<<std::endl<<std::boolalpha<<
int objCount=0;

enum varType{
    STRING,
    NUMBER,
    BOOL,
    OBJECT_T,
    ARRAY_T,
    NULL_T
};

class object;
class myArray;
std::string mapKey, objKey;
int structureType = 0;

class jsonVar{
    private:
    public:
        std::string string_id;
        double number_id;
        bool bool_id;
        int *null_id = (int*)&null_id;
        varType type;
        object *object_id;
        myArray *array_id;

        jsonVar(){
            //std::cout<<"object constructor"<<std::endl;
            this->type = OBJECT_T;
        }

        jsonVar(int id1, double id2){
            //std::cout<<"array constructor"<<std::endl;
            this->type = ARRAY_T;
        }

        jsonVar(std::string id){
            this->string_id = id;
            this->type = STRING;
            //std::cout<<"string constructor, id: "<<id<<std::endl;
        }
        
        jsonVar(double id){
            this->number_id = id;
            this->type = NUMBER;
            //std::cout<<"number constructor, id: "<<id<<std::endl;
        }

        jsonVar(bool id, double random){
            this->bool_id = id;
            this->type = BOOL;
            //std::cout<<"bool constructor, id: "<<std::boolalpha<<bool_id<<std::endl;
        }

        void operator =(double id){ 
            this->type = NUMBER;
            this->number_id = id;
        }

        void operator =(bool id){ 
            this->type = BOOL;;
            this->bool_id = id;
        }

        void operator =(int *null) { 
            this->type = NULL_T;
            this->null_id = NULL;
        }
  
        friend std::string operator + (jsonVar var1, jsonVar var2){
            int tmp_num;
            if(var1.type == NUMBER && var2.type == NUMBER){
                tmp_num = var1.number_id + var2.number_id;
                return std::to_string(tmp_num);
            }
            if(var1.type == STRING && var2.type == STRING){
                return var1.string_id + var2.string_id;
            }
            std::cout<<"ERROR: CAN'T +"<<std::endl;
            return "";
        }

        friend std::string operator + (std::string var1, jsonVar var2){
            if(var2.type == STRING){
                return var1 + var2.string_id;
            }else if(var2.type == NUMBER){
                int tmpNum = stoi(var1);
                return std::to_string(int(tmpNum + var2.number_id));
            }
            return "";
        }

        friend double operator + (double var1, jsonVar var2){
            if(var2.type == NUMBER){
                return var1 + var2.number_id;
            }
            std::cout<<"ERROR: CAN'T +"<<std::endl; 
            return 0;
        }
        
        friend double operator - (jsonVar var1, jsonVar var2){
            if(var1.type == NUMBER && var2.type == NUMBER){
                return var1.number_id - var2.number_id;
            }
            std::cout<<"ERROR: CAN'T -"<<std::endl; 
            return 0;
        }

        friend double operator - (double var1, jsonVar var2){
            if(var2.type == NUMBER){
                return var1 - var2.number_id;
            }
            std::cout<<"ERROR: CAN'T -"<<std::endl; 
            return 0;
        }

        friend double operator - (std::string var1, jsonVar var2){
            if(var2.type == NUMBER){
                int tmpNum = stoi(var1);
                return tmpNum - var2.number_id;
            }
            std::cout<<"ERROR: CAN'T -"<<std::endl; 
            return 0;
        }

        friend double operator * (jsonVar var1, jsonVar var2){
            if(var1.type == NUMBER && var2.type == NUMBER){
                //std::cout<<"* overload"<<std::endl;
                return var1.number_id * var2.number_id;
            }
            std::cout<<"ERROR: CAN'T *"<<std::endl; 
            return 0;
        }

        friend double operator * (double var1, jsonVar var2){
            if(var2.type == NUMBER){
                return var1 * var2.number_id;
            }
            std::cout<<"ERROR: CAN'T *"<<std::endl; 
            return 0;
        }

        friend double operator * (std::string var1, jsonVar var2){
            if(var2.type == NUMBER){
                int tmpNum = stoi(var1);
                return tmpNum * var2.number_id;
            }
            std::cout<<"ERROR: CAN'T *"<<std::endl; 
            return 0;
        }
        
        friend double operator / (jsonVar var1, jsonVar var2){
            if(var1.type == NUMBER && var2.type == NUMBER){
                return var1.number_id / var2.number_id;
            }
            std::cout<<"ERROR: CAN'T /"<<std::endl; 
            return 0;
        }

        friend double operator / (double var1, jsonVar var2){
            if(var2.type == NUMBER){
                return var1 / var2.number_id;
            }
            std::cout<<"ERROR: CAN'T *"<<std::endl; 
            return 0;
        }

         friend double operator / (std::string var1, jsonVar var2){
            if(var2.type == NUMBER){
                int tmpNum = stoi(var1);
                return tmpNum / var2.number_id;
            }
            std::cout<<"ERROR: CAN'T *"<<std::endl; 
            return 0;
        }

        friend double operator % (double var1, jsonVar var2){
            if(var2.type == NUMBER){
                return std::fmod(var1, var2.number_id);
            }
            std::cout<<"ERROR: CAN'T %"<<std::endl; 
            return 0;
        }

        friend double operator % (jsonVar var1, jsonVar var2){
            if(var1.type == NUMBER && var2.type == NUMBER){
                return std::fmod(var1.number_id, var2.number_id);
            }
            std::cout<<"ERROR: CAN'T %"<<std::endl; 
            return 0;
        }

        friend bool operator > (jsonVar var1, jsonVar var2){
            if(var1.type == NUMBER && var2.type == NUMBER){
                //std::cout<<"> overload"<<std::endl;
                return var1.number_id > var2.number_id;
            }
            std::cout<<"ERROR: CAN'T >"<<std::endl; 
            return 0;
        }

        friend bool operator >= (jsonVar var1, jsonVar var2){
            if(var1.type == NUMBER && var2.type == NUMBER){
                //std::cout<<">= overload"<<std::endl;
                return var1.number_id >= var2.number_id;
            }
            std::cout<<"ERROR: CAN'T >="<<std::endl; 
            return 0;
        }

        friend double operator < (jsonVar var1, jsonVar var2){
            if(var1.type == NUMBER && var2.type == NUMBER){
                //std::cout<<"< overload"<<std::endl;
                return var1.number_id < var2.number_id;
            }
            std::cout<<"ERROR: CAN'T <"<<std::endl; 
            return 0;
        }

        friend bool operator <= (jsonVar var1, jsonVar var2){
            if(var1.type == NUMBER && var2.type == NUMBER){
                //std::cout<<"<= overload"<<std::endl;
                return var1.number_id <= var2.number_id;
            }
            std::cout<<"ERROR: CAN'T <="<<std::endl; 
            return 0;
        }

        friend bool operator && (jsonVar var1, jsonVar var2){
            if(var1.type == BOOL && var2.type == BOOL){
                //std::cout<<"&& overload"<<std::endl;
                bool result = (var1.bool_id && var2.bool_id);
                return result;
            }
            std::cout<<"ERROR: CAN'T &&"<<std::endl; 
            return 0;
        }

        friend std::ostream& operator<<(std::ostream& os, jsonVar var) {
            //std::cout<<"ostream overload"<<std::endl;
            if(var.type == STRING){
                os<<var.string_id<<std::endl;
            }
            else if(var.type == NUMBER){
                os<<var.number_id;
                os<<std::endl;
            }
            return os;
        }

        jsonVar operator, (jsonVar var){
            return var;
        }

        jsonVar operator[] (jsonVar var){
            //std::cout<<"[] overload"<<std::endl;
            return var;
        }
};

class object: public jsonVar
{
    private:
    public:
        std::map<std::string, jsonVar> objPairs;
        int objCount = 0;
        object(){
            //std::cout<<"object class"<<std::endl;
        }

        void pairInObject(std::string key, jsonVar value)
        {
            std::pair<std::string, jsonVar> temp (key, value);
            // std::cout<<"object key: "<<key<<" | value: ";
            // switch (value.type)
            // {
            //     case STRING:
            //         std::cout<<value.string_id<<std::endl;
            //         break;
            //     case NUMBER:
            //         std::cout<<value.number_id<<std::endl;
            //         break;
            //     case BOOL:
            //         std::cout<<std::boolalpha<<value.bool_id<<std::endl;
            //         break;
            //     default:
            //         break;
            // }
            objCount++;
            objPairs.insert(temp);
        }

        bool objLookup(std::string key){
            std::map<std::string, jsonVar>::iterator it; 
            for (it = objPairs.begin(); it != objPairs.end(); it++)
            {
                if (it->first == key)   
                {
                   return true;
                }
            }
            return false;
        }
};

class myArray: public jsonVar
{
    private:
    public:
        std::vector<jsonVar> arr;
        myArray()
        {
            //std::cout<<"array class"<<std::endl;
        }

        void printArray()
        {
            for(int i=0; i<arr.size(); i++){
                switch (arr[i].type)
                {
                    case STRING:
                        std::cout<<arr[i].string_id<<", type: STRING"<<std::endl;
                        break;
                    case NUMBER:
                        std::cout<<arr[i].number_id<<", type: NUMBER"<<std::endl;
                        break;
                    case BOOL:
                        std::cout<<std::boolalpha<<arr[i].bool_id<<", type: BOOLEAN"<<std::endl;
                        break;
                    case OBJECT_T:
                        std::cout<<&(arr[i])<<", type: OBJECT"<<std::endl;
                        break;
                    default:
                        break;
                }
            }
        }
};

std::map<std::string, jsonVar> vars;
jsonVar *mapValue, *objValue, *arrayValue;

// inserts a key,value pair in the json variables map
void insertInMap(std::string key, jsonVar value)
{
    //std::cout<<"insert in map"<<std::endl;
    std::pair<std::string, jsonVar> temp (key, value);
    vars.insert(temp);
};

/**
 * if entry = true then the argument is assigned as key in the map
 * if entry = false it creates a new jsonVar and assigns it as value in the map 
*/
jsonVar newVar(std::string name, bool entry){
    if (entry)
    {
        mapKey = name;
        //std::cout<<"json variable, key: "<<mapKey<<std::endl;
        insertInMap(mapKey, *mapValue);
    } else
    {
        if (structureType == 1)
        {
            objValue = new jsonVar(name);
        }
        if (structureType == 2)
        {
            arrayValue = new jsonVar(name);
            mapValue->array_id->arr.insert(mapValue->array_id->arr.end(), arrayValue->string_id);
            //std::cout<<"insert in vector"<<std::endl;
        }
        if (structureType == 0)
        {
            mapValue = new jsonVar(name);
        }
    }
    return *mapValue; 
};

/**
 * if entry = true then the argument is assigned as key in the map
 * if entry = false it creates a new jsonVar and assigns it as value in the map 
*/
jsonVar newVar(double number, bool entry){
    //std::cout<<"structureType: "<<structureType<<std::endl;
    if (entry)
    {
        mapKey = number;
        insertInMap(mapKey, *mapValue);
    } else
    {
        if (structureType == 1)
        {
            objValue = new jsonVar(number);
        }
        if (structureType == 2)
        {
            arrayValue = new jsonVar(number);
            mapValue->array_id->arr.insert(mapValue->array_id->arr.end(), arrayValue->number_id);
            //std::cout<<"insert in vector"<<std::endl;
        }
        if (structureType == 0)
        {
            mapValue = new jsonVar(number);
        }
    }
    return *mapValue; 
};

// behaves like newVar() but for objects
jsonVar objectVar(std::string name, int entry){
    //std::cout<<"call objectVar()"<<std::endl;
    //std::cout<<"structureType: "<<structureType<<std::endl;
    switch (entry)
    {
        case 0:
            objKey = name;
            mapValue->object_id->pairInObject(objKey, *objValue);
            break;
        case 1:
            mapValue = new jsonVar();
            mapValue->object_id = new object();
            structureType = 1;
            //std::cout<<"object id: "<<mapValue->object_id<<std::endl;
            break;
        case 2:
            mapValue = new jsonVar(1,1);
            mapValue->array_id = new myArray();
            structureType = 2;
            //std::cout<<"array id: "<<mapValue->array_id<<std::endl;
            break;
        default:
            break; 
    }
    return *mapValue; 
};

// returns the type of the json var
std::string getType(std::string key){
    std::map<std::string, jsonVar>::iterator it; 
    varType result;
    for (it = vars.begin(); it != vars.end(); it++)
    {
        if (it->first == key)   
        {
            result = it->second.type;
            break;
        }        
    }
    switch (result)
    {
        case 0:
            return "STRING\n";
            break;
        case 1:
            return "NUMBER\n";
            break;
        case 2:
            return "BOOLEAN\n";
            break;
        case 3:
            return "OBJECT\n";
            break;
        case 4:
            return "ARRAY\n";
            break;
        case 5:
            return "NULL\n";
            break;
        default:
            break;
    }
    std::cout<<"(TYPE_OF) ERROR: NO JSON VARIABLE WITH THAT NAME EXISTS"<<std::endl;
    return "";
};

// checks if the object/array is empty
bool isEmpty(std::string key){
    std::map<std::string, jsonVar>::iterator it; 
    for (it = vars.begin(); it != vars.end(); it++)
    {
        if (it->first == key)   
        {
            if(it->second.type == OBJECT_T){
                if(it->second.object_id->objPairs.size() == 0){
                    return true;
                }else{
                    return false;
                }
            }else if(it->second.type == ARRAY_T){
                if (it->second.array_id->arr.empty())
                {
                    return true;
                } else
                {
                    return false;
                } 
            }
        }
    }
    std::cout<<"(IS_EMPTY) ERROR: NO OBJECT/ARRAY WITH THAT NAME EXISTS"<<std::endl;
    return false;
};

// checks if key exists in object
bool hasKey(std::string json ,std::string key){
    std::map<std::string, jsonVar>::iterator it; 
    for (it = vars.begin(); it != vars.end(); it++)
    {
        if (it->first == json)   
        {
            return (it->second.object_id->objLookup(key));
        }
    }
    std::cout<<"(HAS_KEY) ERROR: NO OBJECT WITH THAT NAME EXISTS"<<std::endl;
    return false;
};

// returns the size of the object/array
int mySize (std::string key){
    std::map<std::string, jsonVar>::iterator it; 
    for (it = vars.begin(); it != vars.end(); it++)
    {
        if (it->first == key)   
        {
            if(it->second.type == OBJECT_T){
                return it->second.object_id->objCount;
            }else if(it->second.type == ARRAY_T){
                return it->second.array_id->arr.size();
            }
        }
    }
    std::cout<<"(SIZE_OF) ERROR: NO OBJECT/ARRAY WITH THAT NAME EXISTS"<<std::endl;
    return -1;
};

// prints the json variables map
void printMap()
{
    std::map<std::string, jsonVar>::iterator it; //iterator
    std::cout<<"\n~~~~~~~~~~~~~~~ JSON VAR MAP ~~~~~~~~~~~~~~~"<<std::endl;
    // iterate the map
    for (it = vars.begin(); it != vars.end(); it++)
    {
        std::cout<<"| KEY: "<<it->first<<" | VALUE: ";
        switch (it->second.type)
        {
            case STRING:
                std::cout<<it->second.string_id<<" |, type: STRING"<<std::endl;
                break;
            case NUMBER:
                std::cout<<it->second.number_id<<" |, type: NUMBER"<<std::endl;
                break;
            case BOOL:
                std::cout<<std::boolalpha<<it->second.bool_id<<" |, type: BOOLEAN"<<std::endl;
                break;
            case OBJECT_T:
                std::cout<<&(it->second)<<" |, type: OBJECT"<<std::endl;
                break;
            case ARRAY_T:
                std::cout<<&(it->second)<<" |, type: ARRAY"<<std::endl;

                break;
            default:
                break;
        }   
    }
    //arrayLookup("mpla");
};

// prints the contents of an array
// void arrayLookup(std::string key){
//     std::map<std::string, jsonVar>::iterator it; 
//     for (it = vars.begin(); it != vars.end(); it++)
//     {
//         if (it->first == key)   
//         {
//            if(it->second.type == ARRAY_T){
//                 it->second.array_id->printArray();
//             }
//         }
//     }
// };
