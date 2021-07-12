#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Polygonize { ref class Polygonizer; } } } } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/6/2008 7:45:19 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Polygonize
				{


					/// <summary>
					/// Add every linear element in a point into the polygonizer graph.
					/// </summary>
					public ref class LineStringAdder : IGeometryComponentFilter
					{

						#pragma region Private Variables

					private:
						Polygonizer ^container = nullptr;

						#pragma endregion

						#pragma region Constructors

						/// <summary>
						/// Creates a new instance of LineStringAdder
						/// </summary>
					public:
						LineStringAdder(Polygonizer ^container);

						#pragma endregion

						#pragma region Methods

						/// <summary>
						/// Applies the Filter to the specified geometry
						/// </summary>
						/// <param name="g"></param>
						virtual void Filter(IGeometry ^g);

						#pragma endregion




					};
				}
			}
		}
	}
}
