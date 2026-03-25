#include <iostream>
class CPU
{
public:
	virtual void calculate() = 0;
	virtual ~CPU() = default;
};

class VideoCard
{
public:
	virtual void display() = 0;
	virtual ~VideoCard() = default;
};

class Memory
{
public:
	virtual void storage() = 0;
	virtual ~Memory() = default;
};

//电脑类
class Computer
{
public:
	Computer(CPU* cpu, VideoCard* vc, Memory* mem)
	{
		m_cpu = cpu;
		m_vc = vc;
		m_mem = mem;
	}
	~Computer()
	{
		if (m_cpu != nullptr)
		{
			delete m_cpu;
			m_cpu = nullptr;
		}
		if (m_vc != nullptr)
		{
			delete m_vc;
			m_vc = nullptr;
		}
		if (m_mem != nullptr)
		{
			delete m_mem;
			m_mem = nullptr;
		}
	}
	//工作函数
	void work()
	{
		//调用接口，使工作
		m_cpu->calculate();
		m_vc->display();
		m_mem->storage();
	}

private:
	CPU* m_cpu;
	VideoCard* m_vc;
	Memory* m_mem;
};

class IntelCPU :public CPU
{
public:
	virtual void calculate()
	{
		std::cout << "Intel CPU开始计算了！" << std::endl;
	}
};

class IntelVideoCard :public VideoCard
{
public:
	virtual void display()
	{
		std::cout << "Intel 显卡开始显示了！" << std::endl;
	}
};

class IntelMemory :public Memory
{
public:
	virtual void storage()
	{
		std::cout << "Intel 内存开始存储了！" << std::endl;
	}
};

class DellCPU :public CPU
{
public:
	virtual void calculate()
	{
		std::cout << "Dell CPU开始计算了！" << std::endl;
	}
};

class DellVideoCard :public VideoCard
{
public:
	virtual void display()
	{
		std::cout << "Dell 显卡开始显示了！" << std::endl;
	}
};

class DellMemory :public Memory
{
public:
	virtual void storage()
	{
		std::cout << "Dell 内存开始存储了！" << std::endl;
	}
};

void test01()
{
	CPU* intelCpu = new IntelCPU;
	VideoCard* intelVc = new IntelVideoCard;	
	Memory* intelMem = new IntelMemory;

	//第一台电脑是第一代，使用Intel的CPU、显卡和内存
	Computer* computer1 = new Computer(intelCpu, intelVc, intelMem);
	computer1->work();
	delete computer1;
	std::cout << "-----------------------------" << std::endl;
	//第二台电脑是第二代，使用Dell的CPU、显卡和内存
	CPU* dellCpu = new DellCPU;
	VideoCard* dellVc = new DellVideoCard;
	Memory* dellMem = new DellMemory;
	Computer* computer2 = new Computer(dellCpu, dellVc, dellMem);
	computer2->work();
	delete computer2;
	std::cout << "-----------------------------" << std::endl;
	//第三台电脑
	Computer* computer3 = new Computer(new IntelCPU, new DellVideoCard, new DellMemory);
	computer3->work();
	delete computer3;
}
int main()
{

	test01();
	return 0;
}