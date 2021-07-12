#include "Program.h"
#include "EPSG_Reference.frmMain.h"


namespace EPSG_Reference
{

	void Program::Main()
	{
		Application::EnableVisualStyles();
		Application::SetCompatibleTextRenderingDefault(false);
		frmMain tempVar();
		Application::Run(&tempVar);


	}
}
