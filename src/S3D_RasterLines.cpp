
void S3D_DrawLineX(S3D_Renderer* renderer, int row, int x0, int x1, Color color)
{
	if (x0 > x1) std::swap(x0, x1);

	S3D_Rectangle bounds;
	bounds.min.x = x0;
	bounds.max.x = x1;
	bounds.min.y = row;
	bounds.max.y = row;
	assert(S3D_CheckScreenContainsRec(renderer, bounds));

	// for x in x0 to x1:
	//		set pixel at x, row
	for(int xAxis = x0; xAxis < x1; xAxis++)
	{
		S3D_SetPixelColor(renderer->color_buffer, xAxis, row, color);
	}
}

void S3D_DrawLineY(S3D_Renderer* renderer, int col, int y0, int y1, Color color)
{
	if (y0 > y1) std::swap(y0, y1);

	S3D_Rectangle bounds;
	bounds.min.y = y0;
	bounds.max.y = y1;
	bounds.min.x = col;
	bounds.max.x = col;
	if (!S3D_CheckScreenContainsRec(renderer, bounds)) { return; };

	// for y in y0 to y1:
	//		set pixel at col, y
	for(int yAxis = y0; yAxis < y1; yAxis++)
	{
		S3D_SetPixelColor(renderer->color_buffer, col, yAxis, color);
	}
}

void S3D_DrawLine(S3D_Renderer* renderer, int x0, int y0, int x1, int y1, Color color0, Color color1 = BLANK)
{
	int dx = x1 - x0;
	int dy = y1 - y0;

	S3D_Rectangle bounds;
	bounds.min.x = x0 < x1 ? x0 : x1;
	bounds.min.y = y0 < y1 ? y0 : y1;
	bounds.max.x = bounds.min.x + abs(dx);
	bounds.max.y = bounds.min.y + abs(dy);
	if (!S3D_CheckScreenContainsRec(renderer, bounds)) { return;  }


	// Define the steps
	float steps = 0.f;
	float x_step = 0.f;
	float y_step = 0.f;

	// Get assign the abs of dx OR dy depending who is greater.
	if(abs(dx) > abs(dy)) 
	{
		steps = abs(dx);
	}
	else
	{
		steps = abs(dy);
	}

	// Assign the step for X and Y
	x_step = (dx / (float)steps);
	y_step = (dy / (float)steps);

	// Set the Pixels at the coords
	float x = x0;
	float y = y0;

	S3D_SetPixelColor(renderer->color_buffer, x, y, color0);
	for(int i = 0; i < steps; i++)
	{
		x += x_step;
		y += y_step;
		S3D_SetPixelColor(renderer->color_buffer, x, y, color0);
	}

}
