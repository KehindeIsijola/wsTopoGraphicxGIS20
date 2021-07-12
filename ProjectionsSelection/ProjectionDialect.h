using namespace System;

	public ref class ProjectionDialect
	{
	public:
		ProjectionDialect(String ^proj);

		property String ^Definition;

		property DialectFormat ^Format;
	};