#pragma once

using namespace System;

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/12/2009 10:46:15 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// A pre-configured status strip with a thread safe Progress function
		/// </summary>
		[ToolboxBitmap(R"(StatusStrip.ico)")]
		public ref class mwStatusStrip : StatusStrip, IProgressHandler
		{
			/// <summary>
			/// Creates a new instance of the StatusStrip which has a built in, thread safe Progress handler
			/// </summary>
		public:
			virtual ~mwStatusStrip()
			{
				this->DisposeObject(true);
			}

		private protected:
			!mwStatusStrip()
			{
				this->DisposeObject(false);
			}

		public:
			mwStatusStrip();

			/// <summary>
			/// This method is thread safe so that people calling this method don't cause a cross-thread violation
			/// by updating the progress indicator from a different thread
			/// </summary>
			/// <param name="key">A string message with just a description of what is happening, but no percent completion information</param>
			/// <param name="percent">The integer percent from 0 to 100</param>
			/// <param name="message">A message</param>
			void Progress(String ^key, int percent, String ^message);

		private:
			delegate void UpdateProg(String ^key, int percent, String ^message);

			void UpdateProgress(String ^key, int percent, String ^message);


			/// <summary>
			/// Required designer variable.
			/// </summary>
			System::ComponentModel::IContainer ^components = nullptr;

			/// <summary>
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);

			#pragma region Component Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			#pragma endregion
		};
	}
}
