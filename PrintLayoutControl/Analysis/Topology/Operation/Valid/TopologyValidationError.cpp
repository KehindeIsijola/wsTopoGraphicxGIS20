#include "TopologyValidationError.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Valid
				{

					TopologyValidationError::TopologyValidationError(TopologyValidationErrors errorType, Coordinate ^pt)
					{
						this->errorType = errorType;
						if (pt != nullptr)
						{
							this->pt = safe_cast<Coordinate^>(pt->Clone());
						}
					}

					TopologyValidationError::TopologyValidationError(TopologyValidationErrors errorType) : TopologyValidationError(errorType, nullptr)
					{
					}

					Coordinate ^TopologyValidationError::Coordinate::get()
					{
						return pt;
					}

					TopologyValidationErrors TopologyValidationError::ErrorType::get()
					{
						return errorType;
					}

					String ^TopologyValidationError::Message::get()
					{
						return errMsg[safe_cast<int>(errorType)];
					}

					String ^TopologyValidationError::ToString()
					{
						return Message + " at or near point " + pt;
					}
				}
			}
		}
	}
}
