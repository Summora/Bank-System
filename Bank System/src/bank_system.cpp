#include <iostream>
#include "clsLoginScreen.h"
#include <iomanip>
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUtil.h"
using namespace std;



int main()

{

	while (true)
	{
		clsLoginScreen::showLoginScreen();
	}

	return 0;
}
