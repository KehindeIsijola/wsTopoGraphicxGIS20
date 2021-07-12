#pragma once

using namespace System;

#include "IBasicGeometry.h"
#include "ICoordinate.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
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
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// This is a BasicGeometry that contains information about a specific point.
		/// The easier way to do this is have the IPoint inherit the IBasicGeometry
		/// and the store implementations for ICoordinate.
		/// </summary>
		public interface class IBasicPoint : IBasicGeometry, ICoordinate
		{


		};
	}
}
