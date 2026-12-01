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
	S3D_Mesh sphere;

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

		

		S3D_LoadMeshSphere(&sphere);

	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		//S3D_DrawTriangleWireframes(renderer, triangles_verts[0], triangles_verts[1], triangles_verts[2], RED);
		
		
		Matrix rotationAndScale = MatrixScale(0.25, 0.25, 0.25) * MatrixRotateZ(30.f * DEG2RAD * GetTime()) * MatrixRotateX(100.f * DEG2RAD * GetTime());

		for(size_t i = 0; i < sphere.indices.size(); i +=3 )
		{
			// Get correct index from 0 to 2
			uint16_t index0 = sphere.indices[i + 0];
			uint16_t index1 = sphere.indices[i + 1];
			uint16_t index2 = sphere.indices[i + 2];

			// Get the NDCs needed to properly render the shape
			Vector3 ndc0 = sphere.positions[index0];
			Vector3 ndc1 = sphere.positions[index1];
			Vector3 ndc2 = sphere.positions[index2];

			ndc0 *= rotationAndScale;
			ndc1 *= rotationAndScale;
			ndc2 *= rotationAndScale;

			S3D_DrawTriangleWireframes(renderer, ndc0, ndc1, ndc2, RED);
		}

		
	}
};


class Demo5 : public Demo
{
public:
	S3D_Mesh planet;
	S3D_Camera camera;


	void Load(S3D_Renderer* renderer) final
	{
		S3D_LoadMeshSphere(&planet);
		S3D_CameraLookAt(&camera, { 75., 60., 45.f }, Vector3Zeros, Vector3UnitY);
		S3D_CameraPerspective(&camera, 90.f, renderer->width / (float)renderer->height, 0.01f, 1000.f); // Setting the projection one time.
	}

	void CreatePlanet(S3D_Renderer* renderer,float planet_radius, float planet_rotationSpeed, float planet_orbitSpeed, Vector3 planet_translation, Color planet_color, Matrix view, Matrix projection)
	{

		float time = GetTime();

		Matrix scale = MatrixScale(planet_radius, planet_radius, planet_radius);
		Matrix self_rotation = MatrixRotateZ(planet_rotationSpeed * time);
		Matrix translation = MatrixTranslate(planet_translation.x, planet_translation.y, planet_translation.z);
		Matrix orbit_rotation = MatrixRotateY(planet_orbitSpeed * time);

		Matrix model = scale * self_rotation * translation * orbit_rotation;
		Matrix mvp = model * view * projection;
		S3D_DrawMeshWireframes(renderer, planet, mvp, planet_color);
	}

	void Update(S3D_Renderer* renderer) final
	{
		S3D_ClearColor(renderer, BLACK);
		S3D_CameraUpdate(&camera, 50.f, 50.f); // Allows us to move the Camera around the world.

		Matrix projection = S3D_CameraProjMatrix(camera);
		Matrix view = S3D_CameraViewMatrix(camera);

		CreatePlanet(renderer, 5, (1.f / 48.f), 0, Vector3Zeros, ORANGE, view, projection); // The Sun

		CreatePlanet(renderer, 0.5, (1.f / 117.f), (1.f / 0.5f), Vector3UnitX * 10.0f, RED, view, projection); // Mercury

		CreatePlanet(renderer, 1, (1.f / 486.f), (1.f / 0.8f), Vector3UnitX * 20.0f, YELLOW, view, projection); // Venus

		CreatePlanet(renderer, 2, (1.f / 2.f), 1.f, Vector3UnitX * 30.0f, GREEN, view, projection); // Earth

		CreatePlanet(renderer, 1.5, (1.f / 2.2f), (1.f / 2.f), Vector3UnitX * 40.0f, BURGUNDY, view, projection); // Mars

		CreatePlanet(renderer, 4, (1.f / 0.8f), (1.f / 11.f), Vector3UnitX * 50.0f, YELLOW, view, projection); // Jupiter

		CreatePlanet(renderer, 3, 1.f, (1.f / 29.f), Vector3UnitX * 60.0f, ORANGE, view, projection); // Saturn

		CreatePlanet(renderer, 3.5, (1.f / 1.6f), (1.f / 84.f), Vector3UnitX * 70.0f, PURPLE, view, projection); // Uranus

		CreatePlanet(renderer, 5, (1.f / 48.f), (1.f / 164.f), Vector3UnitX * 80.0f, BLUE, view, projection); // Neptune


	}
};
