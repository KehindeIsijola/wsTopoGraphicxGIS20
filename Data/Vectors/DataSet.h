#pragma once

using namespace System;

#include "../IDataSet.h"
#include "../SpaceTimeSupport.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IDataSet; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/28/2009 12:00:28 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace TopoGraphicxGIS::Projections;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// DataSet
		/// </summary>
		public ref class DataSet : IDataSet
		{
			#pragma region Private Variables
		private:
			String ^_name;
			ProjectionInfo ^_projection;
			TopoGraphicxGIS::Data::SpaceTimeSupport _spaceTimeSupport = safe_cast<TopoGraphicxGIS::Data::SpaceTimeSupport>(0);
			String ^_typeName;
			IDataSet ^_internalDataSet;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DataSet
			/// </summary>
		protected:
			DataSet();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Overridable in specific classes if necessary
			/// </summary>
		public:
			virtual void Close();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the string name
			/// </summary>
			property String ^Name
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or set the projection string
			/// </summary>
			property ProjectionInfo ^Projection
			{
				virtual ProjectionInfo ^get() sealed;
				virtual void set(ProjectionInfo ^value) sealed;
			}

			/// <summary>
			/// Gets an enumeration specifying if this data supports time, space, both or neither.
			/// </summary>
			property TopoGraphicxGIS::Data::SpaceTimeSupport SpaceTimeSupport
			{
				virtual TopoGraphicxGIS::Data::SpaceTimeSupport get() sealed;
				virtual void set(TopoGraphicxGIS::Data::SpaceTimeSupport value) sealed;
			}

			/// <summary>
			/// Gets or sets the string type name that identifies this dataset
			/// </summary>
			property String ^TypeName
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the internal dataset
			/// </summary>
		protected:
			property IDataSet ^InternalDataSet
			{
				IDataSet ^get();
				void set(IDataSet ^value);
			}

			#pragma endregion



		};
	}
}
