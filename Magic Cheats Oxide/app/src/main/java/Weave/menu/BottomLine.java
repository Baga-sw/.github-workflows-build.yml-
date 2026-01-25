package Weave.menu;

import Weave.Utils;
import android.app.Activity;
import android.content.Context;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.graphics.drawable.GradientDrawable;
import android.os.Build;
import android.view.Gravity;
import android.view.WindowManager;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.RadioGroup.LayoutParams;
import android.widget.Toast;
import android.view.View;

public class BottomLine {
	Context context;
	
	public LinearLayout mainlayout, line;
	public SwipeListener swipes;
	
	FrameLayout parentBox;
	
	public Callback callback;
	public void setCallback(Callback call) {
		callback = call;
	}
	
	public static interface Callback {
		public void onSwipe();
	}
	
	public void addOnScreen() {
		parentBox = new FrameLayout(context);

		//parentBox.setOnTouchListener(handleMotionTouch);
		WindowManager wmManager = ((Activity)context).getWindowManager();
		int aditionalFlags=0;
		if (Build.VERSION.SDK_INT >= 11)
			aditionalFlags = WindowManager.LayoutParams.FLAG_SPLIT_TOUCH;
		if (Build.VERSION.SDK_INT >=  3)
			aditionalFlags = aditionalFlags | WindowManager.LayoutParams.FLAG_ALT_FOCUSABLE_IM;
		WindowManager.LayoutParams wmParams = new WindowManager.LayoutParams(
			WindowManager.LayoutParams.WRAP_CONTENT,
			WindowManager.LayoutParams.WRAP_CONTENT,
			0, 0,
			WindowManager.LayoutParams.TYPE_APPLICATION,
			WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE |
			WindowManager.LayoutParams.FLAG_LAYOUT_IN_OVERSCAN |
			WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN |
			aditionalFlags,
			PixelFormat.TRANSPARENT
		);
		wmParams.gravity = Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL;
		
		wmManager.addView(parentBox, wmParams);
		parentBox.addView(mainlayout);
	}
	
	public void swipe() {
		if (callback != null) {callback.onSwipe();}
	}
	
	public BottomLine(Context ctx) {
		context = ctx;
		
		swipes = new SwipeListener(context) {
			public void onSwipeUp() {
				swipe();
			}
		};
		
		mainlayout = new LinearLayout(context);
		{ // Main layout background
			mainlayout.setLayoutParams(new LayoutParams(Utils.dp(context, 200), Utils.dp(context, 20)));
			mainlayout.setGravity(Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL);
			
			line = new LinearLayout(context);
			{ // Line open design
				// Измените размеры кнопки
                int buttonWidth = Utils.dp(context, 180);
                int buttonHeight = Utils.dp(context, 30);

// Создайте GradientDrawable с синим цветом
                GradientDrawable grad = new GradientDrawable();
                grad.setColor(Color.BLUE);  // Замените на ваш желаемый цвет
                grad.setCornerRadius(buttonHeight / 2);  // Для закругления углов

// Установите параметры кнопки
                // Установите параметры кнопки
                
                
                line.setBackgroundDrawable(grad);
                line.setElevation(15f);
                
                
                line.setLayoutParams(new LayoutParams(buttonWidth, buttonHeight));
                
				
				mainlayout.setPadding(5,0,5,10);
				mainlayout.addView(line, -1, Utils.dp(context, 5));
			}
		}
		
		mainlayout.setOnClickListener(new View.OnClickListener() {
                @Override
                public void onClick(View v) {
                    swipe();
                }
            });
        
		line.setOnClickListener(new View.OnClickListener() {
                @Override
                public void onClick(View v) {
                    swipe();
                }
            });
        
		addOnScreen();
	}
}
