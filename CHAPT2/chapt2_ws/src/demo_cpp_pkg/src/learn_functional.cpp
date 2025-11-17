#include<iostream>
#include<functional>

//自由函数
void save_with_free_fun(const std::string &filename)
{
    std::cout<<"自由函数= "<<filename<<std::endl;
}

//成员函数
class FileSaver
{
public:
    FileSaver() = default;
    ~FileSaver() = default;
    void save_with_member_fun(const std::string &filename)
    {
        std::cout<<"成员方法    = "<<filename<<std::endl;
    };
};

int main()
{
    FileSaver fs;

    //lambda表达式
    auto save_with_lambda = [](const std::string &filename)->void
    {
        std::cout<<"lambda表达式= "<<filename<<std::endl;
    };
    save_with_free_fun("file1.txt");
    fs.save_with_member_fun("file2.txt");
    save_with_lambda("file3.txt");

    std::function<void(const std::string &)> save1 = save_with_free_fun;
    std::function<void(const std::string &)> save2 = save_with_lambda;

    //成员函数放入包装器
    std::function<void(const std::string &)> save3 = std::bind(&FileSaver::save_with_member_fun, &fs, std::placeholders::_1);
    
    save1("file4.txt");
    save2("file5.txt");
    save3("file6.txt");
    
    
    return 0;
}