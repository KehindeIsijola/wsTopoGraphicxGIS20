#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IFeature; } }
namespace TopoGraphicxGIS { namespace Data { ref class FeatureEventArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/12/2009 3:28:34 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Data;
using namespace System;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// IFeatureList
		/// </summary>
		public interface class IFeatureList : IList<IFeature^>
		{
			#pragma region Events


			/// <summary>
			/// Occurs when a new feature is added to the list
			/// </summary>
			event EventHandler<FeatureEventArgs^> ^FeatureAdded;

			/// <summary>
			/// Occurs when a feature is removed from the list.
			/// </summary>
			event EventHandler<FeatureEventArgs^> ^FeatureRemoved;

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Resumes events
			/// </summary>
			void ResumeEvents();

			/// <summary>
			/// Temporarilly disables events
			/// </summary>
			void SuspendEvents();

			/// <summary>
			/// This is a re-expression of the features using a strong typed
			/// list.  This may be the inner list or a copy depending on
			/// implementation.
			/// </summary>
			/// <returns>The features as a List of IFeature.</returns>
			List<IFeature^> ^ToList();



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets whether or not the events have been suspended
			/// </summary>
			property bool EventsSuspended{bool get();}

			/// <summary>
			/// If this is false, then features will be added to the list without copying over attribute table information.
			/// This will allow the attributes to be loaded in a more on-demand later.
			/// </summary>
			property bool IncludeAttributes{bool get(); void set(bool value);}

			#pragma endregion




		};
	}
}
