#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/26/2008 10:05:50 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// ProcessStartedArgs Event Arguments, mainly used for logging purposes
		/// </summary>
		public ref class ProcessStartedArgs : EventArgs
		{
			#pragma region Private Variables


		private:
			String ^_name;
			List<String^> ^_ParameterNames;
			List<String^> ^_ParameterValues;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ProcessStarted, but doesn't set any of the properties
			/// </summary>
		protected:
			ProcessStartedArgs();

			/// <summary>
			/// Creates a new instance of ProcessStartedArgs for parameterless processes
			/// </summary>
			/// <param name="name">The name of the process</param>
		public:
			ProcessStartedArgs(String ^name);

			/// <summary>
			/// Creates a new instance of ProcessStartedArgs class for processes that have several parameters
			/// </summary>
			/// <param name="name">The name of the process to start</param>
			/// <param name="parameterNames">The list of the names of the parameters</param>
			/// <param name="parameterValues">The list of the string equivalent of the values of the parameters.</param>
			ProcessStartedArgs(String ^name, List<String^> ^parameterNames, List<String^> ^parameterValues);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the name of the parameters
			/// </summary>
			property String ^Name
			{
				String ^get();
			protected:
				void set(String ^value);
			}

			/// <summary>
			/// Gets the names for each parameter for this process
			/// </summary>
			property List<String^> ^ParameterNames
			{
				List<String^> ^get();
			protected:
				void set(List<String^> ^value);
			}

			/// <summary>
			/// Gets a string version of the value for each parameter in this process
			/// </summary>
			property List<String^> ^ParameterValues
			{
				List<String^> ^get();
			protected:
				void set(List<String^> ^value);
			}


			#pragma endregion



		};
	}
}
