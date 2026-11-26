 class Demo
{
public:
	virtual void Load(S3D_Renderer* renderer) {}
	virtual void Unload(S3D_Renderer* renderer) {}

	virtual void Update(S3D_Renderer* renderer) {}
	virtual void Draw(S3D_Renderer* renderer) {}
};

// Screen-space gradient
class Demo1 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		float t = sinf(GetTime()) * 0.5f + 0.5f;
		//Color color = WHITE;
		//color.g++; // "Overflow"  -- wraps from highest (255) to lowest (0)
		//color.g--; // "Underflow" -- wraps from lowest (0) to 255 (highest)
		// If you pass a value less than 0.0 or greater than 1.0 to ColorFromNormalized, expect problems!
		for (int x = 0; x < renderer->width; x++)
		{
			for (int y = 0; y < renderer->height; y++)
			{
				float u = x / (float)(renderer->width  - 1);
				float v = y / (float)(renderer->height - 1);
				Color color = ColorFromNormalized({ u, v, t, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
};

// NDC circle
class Demo2 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		for (int x = 0; x < renderer->width; x++)
		{
			for (int y = 0; y < renderer->height; y++)
			{
				float u = x / (float)(renderer->width - 1);
				float v = y / (float)(renderer->height - 1);
				Vector3 ndc = S3D_ScreenToNDC(renderer, { x, y }); // [-1..1]

				// Visualize how S3D_ScreenToNDC transforms uvs to screen centre
				//ndc = Vector3Clamp(ndc, Vector3Zeros, Vector3Ones);
				//Color color = ColorFromNormalized({ ndc.x, ndc.y, 0.0f, 1.0f });

				// ColorFromNormalized will overflow unless we clamp!
				float d = Vector3Length(ndc);
				d = fminf(d, 1.0f);
				Color color = ColorFromNormalized({ d, d, d, 1.0f });
				S3D_SetPixelColor(renderer->color_buffer, x, y, color);
			}
		}
	}
};

class Demo3 : public Demo
{
public:
	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		
		// Creating the Square in the middle of the scene
		S3D_Rectangle middleRec;
		middleRec.min = Vector2i{ (renderer->width / 2) - 10,  (renderer->height / 2) - 10 };
		middleRec.max = Vector2i{ (renderer->width / 2) + 10,  (renderer->height / 2) + 10 };
		
		// Creating a border around the scene
		S3D_Rectangle borderRec;
		borderRec.min = Vector2i{ 0, 0 };
		borderRec.max = Vector2i{ renderer->width - 1, renderer->height - 1 };

		// Mouse Pos Clamped to the Screen Width / Height
		Vector2i mousePosClampedToScreen = S3D_ClampToScreen(renderer, S3D_GetMousePosition(renderer));

		
		// Checking if the MousePos + the radius is greater than the ScreenSize Min AND less than the ScreenSize Max
		if((S3D_GetMousePosition(renderer).x + 5) < renderer->width - 1 && (S3D_GetMousePosition(renderer).y + 5) < renderer->height - 1 && (S3D_GetMousePosition(renderer).x + 5) > 10 && (S3D_GetMousePosition(renderer).y + 5) > 10)
		{
			S3D_DrawCircle(renderer, mousePosClampedToScreen.x, mousePosClampedToScreen.y, 5, MAGENTA);
			S3D_DrawCircleLines(renderer, mousePosClampedToScreen.x, mousePosClampedToScreen.y, 5, WHITE);
		}
		
		// Draw All Lines needed
		S3D_DrawRectangleLines(renderer, borderRec, BLUE);
		S3D_DrawLineX(renderer, 100, 0, renderer->width - 1, RED);
		S3D_DrawLineY(renderer, 100, 0, renderer->height - 1, GREEN);
		S3D_DrawLine(renderer, renderer->width / 2, renderer->height / 2, mousePosClampedToScreen.x, mousePosClampedToScreen.y, BLUE, RED);

		S3D_DrawRectangle(renderer, middleRec, RED);
		S3D_DrawRectangleLines(renderer, middleRec, GREEN);


		// Functions you need to implement and test:
		//S3D_DrawLineX; ... Completed
		//S3D_DrawLineY; ... Completed
		//S3D_DrawLine; ... Completed
		//S3D_DrawRectangle; .. Completed
		//S3D_DrawRectangleLines; .. Completed

		// Functions that may be useful for your test:
		//S3D_GetMousePosition;
		//S3D_ClampToScreen;
	}
};


class Demo4 : public Demo
{
public:
	std::vector<Vector3> triangles_verts;
	std::vector<Vector3> plane_verts;
	std::vector<int> plane_indices;

	void Load(S3D_Renderer* renderer) final
	{
		// Triangle Wireframe
		triangles_verts.resize(3);
		triangles_verts[0] = { 0.0f, 0.5f, 0.0f };
		triangles_verts[1] = { -0.5f, -0.5f, 0.0f };
		triangles_verts[2] = { 0.5f, -0.5f, 0.0f };

		// Maps the vertices to rectangles.
		plane_verts.resize(4);
		plane_verts[0] = { 0.75f, 0.75f, 0.0f }; // Top-right
		plane_verts[1] = { -0.75f, 0.75f, 0.0f }; // Top-left
		plane_verts[2] = { -0.75f, -0.75f, 0.0f }; // Bottom-left
		plane_verts[3] = { 0.75f, -0.75f, 0.0f }; // Bottom-right

		// Indices to Render it in
		plane_indices.resize(6);
		plane_indices[0] = 0;
		plane_indices[1] = 1;
		plane_indices[2] = 2;

		plane_indices[3] = 0;
		plane_indices[4] = 2;
		plane_indices[5] = 3;

	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		//S3D_DrawTriangleWireframes(renderer, triangles_verts[0], triangles_verts[1], triangles_verts[2], RED);
		

		for(size_t i = 0; i <plane_indices.size(); i +=3 )
		{
			// Get correct index from 0 to 2
			uint16_t index0 = plane_indices[i + 0];
			uint16_t index1 = plane_indices[i + 1];
			uint16_t index2 = plane_indices[i + 2];

			// Get the NDCs needed to properly render the shape
			Vector3 ndc0 = plane_verts[index0];
			Vector3 ndc1 = plane_verts[index1];
			Vector3 ndc2 = plane_verts[index2];

			S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, RED);
		}
	}
};
