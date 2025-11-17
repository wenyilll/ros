#include<iostream>
#include<memory>

int main()
{
    auto p1 = std::make_shared<std::string>("this is a string");//std::make_shared<数据类型/类名>(初始化参数);
    //返回值，对应类的共享指针 类型 std::shared_ptr<数据类型/类名>
    std::cout<<"p1的引用计数p1.use_count() = "<<p1.use_count()<<std::endl;
    std::cout<<"p1的指向内存地址 p1.get() = "<<p1.get()<<std::endl;

    auto p2 = p1;//p2指向p1指向的内存，引用计数加1
    std::cout<<"p1的引用计数p1.use_count() = "<<p1.use_count()<<std::endl;
    std::cout<<"p1的指向内存地址 p1.get() = "<<p1.get()<<std::endl;

    std::cout<<"p2的引用计数p2.use_count() = "<<p2.use_count()<<std::endl;
    std::cout<<"p2的指向内存地址 p2.get() = "<<p2.get()<<std::endl;

    p1.reset();//p1不再指向内存，引用计数减1
    std::cout<<"p1的引用计数p1.use_count() = "<<p1.use_count()<<std::endl;
    std::cout<<"p1的指向内存地址 p1.get() = "<<p1.get()<<std::endl;
    std::cout<<"p2的引用计数p2.use_count() = "<<p2.use_count()<<std::endl;
    std::cout<<"p2的指向内存地址 p2.get() = "<<p2.get()<<std::endl;
    std::cout<<"p2指向的字符串内容 *p2 = "<<*p2<<std::endl;
    return 0;

}