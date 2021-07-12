#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ILogManager; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/26/2008 9:33:56 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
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
		/// <summary>
		/// This component allows customization of how processes are handled
		/// </summary>
		public ref class ProcessManager
		{
			#pragma region Private Variables

		private:
			ILogManager ^_logManager;





			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			/// <summary>
			/// This variable returns the default process manager for the entire project.  There is only
			/// one of these, and if it is requested before it is assigned, a new ProcessManager will be created.
			/// </summary>
		public:
			ProcessManager ^DefaultProcessManager = gcnew ProcessManager();

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the ProcessManager
			/// </summary>
			ProcessManager();





			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the implementation of ILogManager that this ProcessManager should use.  This does not
			/// necessarilly have to be the same log manager as the default, but if no log manager is specified,
			/// the default is used.
			/// </summary>
			property ILogManager ^MyLogManager
			{
				ILogManager ^get();
				void set(ILogManager ^value);
			}

			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();



			#pragma endregion



		};
	}
}
