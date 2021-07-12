#include "TopoGraphicxGIS.Components.ProcessManager.h"
#include "ILogManager.h"
#include "LogManager.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Text;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ProcessManager::ProcessManager()
		{

			InitializeComponent();
			// When someone creates a process manager it automatically assumes that it should be the default.
			// If this is not the case, then DefaultProcessManager should be set at a different time.
			DefaultProcessManager = this;

			// By default, this gets set to the default log manager
			_logManager = LogManager::DefaultLogManager;
		}

		ILogManager ^ProcessManager::MyLogManager::get()
		{
			return _logManager;
		}

		void ProcessManager::MyLogManager::set(ILogManager ^value)
		{
			_logManager = value;
		}

		void ProcessManager::InitializeComponent()
		{
			components = gcnew System::ComponentModel::Container();
		}
	}
}
