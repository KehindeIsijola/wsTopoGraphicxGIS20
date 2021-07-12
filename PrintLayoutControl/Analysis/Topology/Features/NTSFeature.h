#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace GoingOut { ref class IAttributesTable; } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Diagnostics;
using namespace System::Text;

using namespace MapWindow::Geometries;

namespace MapWindow
{
	namespace GoingOut
	{
		/// <summary>
		/// 
		/// </summary>
		[Serializable]
		public ref class NTSFeature
		{

			#pragma region Fields      

		private:
			Geometry ^geometry = nullptr;

			/// <summary>
			/// Geometry representation of the feature.
			/// </summary>
		public:
			property Geometry ^Geometry
			{
				virtual Geometry ^get();
				virtual void set(Geometry ^value);
			}

		private:
			IAttributesTable ^attributes = nullptr;

			/// <summary>
			/// Attributes table of the feature.
			/// </summary>
		public:
			property IAttributesTable ^Attributes
			{
				virtual IAttributesTable ^get();
				virtual void set(IAttributesTable ^value);
			}

			#pragma endregion

			#pragma region Constructor

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geometry"></param>
			/// <param name="attributes"></param>
			NTSFeature(Geometry ^geometry, IAttributesTable ^attributes);

			/// <summary>
			/// 
			/// </summary>
			NTSFeature();



			#pragma endregion

		};
	}
}
