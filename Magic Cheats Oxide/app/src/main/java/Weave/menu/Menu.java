package Weave.menu;

import android.animation.ArgbEvaluator;
import android.animation.ObjectAnimator;
import android.animation.PropertyValuesHolder;
import android.animation.ValueAnimator;
import android.app.Activity;
import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.PixelFormat;
import android.graphics.PorterDuff;
import android.graphics.drawable.GradientDrawable;
import android.os.Build;
import android.view.Gravity;
import android.view.MotionEvent;
import android.view.View;
import android.view.View.OnClickListener;
import android.view.WindowManager;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.TextView;
import java.util.ArrayList;
import android.os.Handler;
import android.widget.Toast.Callback;
import android.widget.Toast;
import android.widget.ImageView;
import Weave.Utils;
import android.widget.AbsoluteLayout.LayoutParams;

class ColorList {
	
	public static int colorMain () {
		return Color.parseColor("#101010");
	}
	
	public static int colorHeader () {
		return Color.parseColor("#1A1A1A");
	}
	
	public static int colorBody () {
		return Color.parseColor("#141414");
	}
	
	public static int colorGrayLight () {
		return Color.parseColor("#5C5C5C");
	}
	
	public static int colorOrange () {
		return Color.parseColor("#CE04F2");
	}
	
        public static int colorRad() {
	return Color.parseColor("#ff0000");
    }
}

public class Menu {
	private ESPView overlayView;

    public static native void DrawOn(ESPView espView, Canvas canvas);

    private void DrawCanvas(Context context) {
        wmManager = ((Activity)context).getWindowManager();
        int aditionalFlags = 0;
        if (Build.VERSION.SDK_INT >= 11)
            aditionalFlags = WindowManager.LayoutParams.FLAG_SPLIT_TOUCH;
        if (Build.VERSION.SDK_INT >=  3)
            aditionalFlags = aditionalFlags | WindowManager.LayoutParams.FLAG_ALT_FOCUSABLE_IM;
        espParams = new WindowManager.LayoutParams(
            WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.TYPE_APPLICATION,
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE |
            WindowManager.LayoutParams.FLAG_LAYOUT_IN_OVERSCAN |
            WindowManager.LayoutParams.FLAG_LAYOUT_IN_SCREEN |
            WindowManager.LayoutParams.FLAG_TRANSLUCENT_STATUS|
            aditionalFlags,PixelFormat.TRANSPARENT);
        espParams.format = -3;
        espParams.gravity = 17;
        espParams.flags = 24;
        espParams.width = -1;
        espParams.height = -1;
        espParams.x = 0;
        espParams.y = 0;

        wmManager.addView(overlayView, espParams);
    }

	protected int WIDTH,HEIGHT;
    
	protected Context context;
	
	protected FrameLayout parentBox;
	public LinearLayout menulayout; 
	
	protected WindowManager wmManager;
	protected WindowManager.LayoutParams espParams,wmParams;
	
	public SecondPanel panelleft;
	public LinearLayout expandLine;
	public MainPanel panelright;
	
	public BottomLine lineOpen;
	public TextView lastSect;
    
    
	
	public boolean isShow = true;
	
	public ArrayList<Object> views = new ArrayList<>();

	
	public int menuColor = 7;
	public void setMenuColor(int c) {
		menuColor = c;
		panelright.line.setBackgroundColor(menuColor);
		panelright.sectionname.setTextColor(menuColor);
		panelleft.line.setBackgroundColor(menuColor);

	
		for (int i = 0; i < panelleft.pageList.size(); i++) {
			panelleft.pageList.get(i).mainColor = menuColor;
			if (lastSect != null) {
				lastSect.setTextColor(menuColor);
			}
		}
		
	
	
		
		for (Object view : views) {
			if (view instanceof WeaveCheckBox) {
				((WeaveCheckBox) view).colorMain = menuColor;
				if (((WeaveCheckBox) view).isChecked) ((WeaveCheckBox) view).setColor(menuColor);
			}
			if (view instanceof WeaveSeekBar) {
				WeaveSeekBar seek = ((WeaveSeekBar) view);
				GradientDrawable thumb = new GradientDrawable();
				thumb.setColor(menuColor);
				thumb.setSize(30, 30);
				thumb.setCornerRadius(100);
				thumb.setStroke(6, Color.WHITE);
				thumb.setTintMode(PorterDuff.Mode.MULTIPLY);

				seek.slider.setThumb(thumb);

				seek.slider.getProgressDrawable().setColorFilter(menuColor, PorterDuff.Mode.MULTIPLY);
			}
			if (view instanceof WeaveSeekBarFloat) {
				WeaveSeekBarFloat seek = ((WeaveSeekBarFloat) view);
				GradientDrawable thumb = new GradientDrawable();
				thumb.setColor(menuColor);
				thumb.setSize(30, 30);
				thumb.setCornerRadius(100);
				thumb.setStroke(6, Color.WHITE);
				thumb.setTintMode(PorterDuff.Mode.MULTIPLY);

				seek.slider.setThumb(thumb);

				seek.slider.getProgressDrawable().setColorFilter(menuColor, PorterDuff.Mode.MULTIPLY);
			}
		}
	}
        
    
	public void initSettings() {
		int misc = newPage("Misc", "testicon.png", new String[] {"Settings"});

		{ // TEST
			

		}

		{ // Script page
		}
		
	}
	
	protected void init(Context context) {
		this.context = context;
		
		parentBox = new FrameLayout(context);

		//parentBox.setOnTouchListener(handleMotionTouch);
		wmManager = ((Activity)context).getWindowManager();
		int aditionalFlags=0;
		if (Build.VERSION.SDK_INT >= 11)
			aditionalFlags = WindowManager.LayoutParams.FLAG_SPLIT_TOUCH;
		if (Build.VERSION.SDK_INT >=  3)
			aditionalFlags = aditionalFlags | WindowManager.LayoutParams.FLAG_ALT_FOCUSABLE_IM;
		wmParams = new WindowManager.LayoutParams(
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
		wmParams.gravity = Gravity.CENTER;
	}

	public int dpi(float dp) {
		float scale = context.getResources().getDisplayMetrics().density;
		return (int) (dp * scale + 0.5f);
	}
	public static int dp(Context ctx, float dp) {
		float scale = ctx.getResources().getDisplayMetrics().density;
		return (int) (dp * scale + 0.5f);
	}
	
	public int newPage(String name, String path, String[] sects) {
		final int pgid = panelright.newPage(sects.length);
		PageButton butt = panelleft.newPage(name, path, sects, pgid);
		butt.setCallback(new PageButton.onSectChange() {
			public void open(int pagid, int pageopen) {
				showPage(pagid, pageopen);
			}
		});
		return pgid;
	}
			
			
	public void showPage(int pageid, int sectid) {
		panelright.showPage(pageid, sectid);
		for (PageButton butt : panelleft.pageList) {
			for (SectionButton sect : butt.sects) {
				sect.title.setTextColor(ColorList.colorGrayLight());
			}
		}
		panelright.setHead(panelleft.pageList.get(pageid).title.getText().toString(), panelleft.pageList.get(pageid).sects.get(sectid).title.getText().toString(), panelleft.pageList.get(pageid).path);
		panelleft.pageList.get(pageid).sects.get(sectid).title.setTextColor(menuColor);
		lastSect = panelleft.pageList.get(pageid).sects.get(sectid).title;
	}
	
	public void newSpinner(int boxid, String[] texts, WeaveSpinner.Callback call) {
		WeaveSpinner spinner = new WeaveSpinner(context, texts);
		spinner.setCallback(call);
		panelright.getBlock(boxid).addView(spinner);
	}
	
	public void newCheckBox(int boxid, String text, WeaveCheckBox.Callback call) {
		WeaveCheckBox check = new WeaveCheckBox(context);
		check.setText(text);
		check.setCallback(call);
		check.colorMain = menuColor;
		
		views.add(check);
		panelright.getBlock(boxid).addView(check);
	}
	
	public int newBox(int pageid, int sect, String[] name) {
		return panelright.newBlock(pageid, sect, name);
	}
	
	public void newSlider(int boxid, String text, int max, int current, WeaveSeekBar.Callback call) {
		WeaveSeekBar slider = new WeaveSeekBar(context, text, max, current);
		slider.setCallback(call);
		slider.mainColor = menuColor;
		GradientDrawable thumb = new GradientDrawable();
		thumb.setColor(menuColor);
		thumb.setSize(30, 30);
		thumb.setCornerRadius(100);
		//thumb.setPadding(40, 40, 40, 40);
		thumb.setStroke(6, Color.WHITE);
		thumb.setTintMode(PorterDuff.Mode.MULTIPLY);

		slider.slider.setThumb(thumb);

		slider.slider.getProgressDrawable().setColorFilter(menuColor, PorterDuff.Mode.MULTIPLY);
		
		
		views.add(slider);
		panelright.getBlock(boxid).addView(slider);
	}
	public void newSliderFloat(int boxid, String text, float max, float current, WeaveSeekBarFloat.Callback call) {
		WeaveSeekBarFloat slider = new WeaveSeekBarFloat(context, text, max, current);
		slider.setCallback(call);
		slider.mainColor = menuColor;
		GradientDrawable thumb = new GradientDrawable();
		thumb.setColor(menuColor);
		thumb.setSize(30, 30);
		thumb.setCornerRadius(100);
		//thumb.setPadding(40, 40, 40, 40);
		thumb.setStroke(6, Color.WHITE);
		thumb.setTintMode(PorterDuff.Mode.MULTIPLY);

		slider.slider.setThumb(thumb);

		slider.slider.getProgressDrawable().setColorFilter(menuColor, PorterDuff.Mode.MULTIPLY);


		views.add(slider);
		panelright.getBlock(boxid).addView(slider);
	}
	
	public void newButton(int boxid, String text, WeaveButton.Callback call) {
		WeaveButton button = new WeaveButton(context, text);
		button.setCallback(call);
		
		views.add(button);
		panelright.getBlock(boxid).addView(button);
	}
	
	public void newInput(int boxid, String text, WeaveInput.Callback call) {
		WeaveInput button = new WeaveInput(context, text);
		button.setCallback(call);
		views.add(button);
		panelright.getBlock(boxid).addView(button);
	}
	
	public void newColor(int boxid, String text, WeaveColorPicker.Callback call) {
		WeaveColorPicker color = new WeaveColorPicker(context, text);
		color.setCallback(call);
		
		panelright.getBlock(boxid).addView(color);
	}
	
	public void newTitle(int boxid, String text) {
		WeaveTitle titlenew = new WeaveTitle(context, text);
		panelright.getBlock(boxid).addView(titlenew);
	}
	
	public boolean isRainbow = false;
	public void setRainbow() {
		ValueAnimator colorAnim = ObjectAnimator.ofInt(Color.rgb(210,0,0), Color.rgb(210,105,0), Color.rgb(210,210,0), Color.rgb(105,210,0), Color.rgb(0,210,0), Color.rgb(0,210,105), Color.rgb(0,210,210), Color.rgb(0,105,210), Color.rgb(0,0,210), Color.rgb(105,0,210), Color.rgb(210,0,210), Color.rgb(210,0,105));

		colorAnim.setDuration(10000);
		colorAnim.setEvaluator(new ArgbEvaluator());
		colorAnim.setRepeatCount(ValueAnimator.INFINITE);
		colorAnim.setRepeatMode(ValueAnimator.RESTART);
        colorAnim.addUpdateListener(new ValueAnimator.AnimatorUpdateListener() {
			@Override
			public void onAnimationUpdate(ValueAnimator animator) {
				if (isRainbow) {
					setMenuColor((int) animator.getAnimatedValue());
				}
			}
		});
        colorAnim.start();
	}
	
	public void showMenu() {
		isShow = true;
		parentBox.removeAllViews();
		parentBox.addView(menulayout);
		ObjectAnimator scaleDown = ObjectAnimator.ofPropertyValuesHolder(menulayout, 
																		 PropertyValuesHolder.ofFloat("scaleX", 0f, 1.0f),
																		 PropertyValuesHolder.ofFloat("scaleY", 0f, 1.0f));															 PropertyValuesHolder.ofFloat("scaleY", 0f, 1.0f);
		scaleDown.setDuration(0);
		scaleDown.start();
	}

	public void hideMenu() {
		isShow = false;
		ObjectAnimator scaleDown = ObjectAnimator.ofPropertyValuesHolder(menulayout, 
																		 PropertyValuesHolder.ofFloat("scaleX", 1.0f, 0f),
																		 PropertyValuesHolder.ofFloat("scaleY", 1.0f, 0f));
		scaleDown.setDuration(0);
		scaleDown.start();
		new Handler().postDelayed(new Runnable() {
				public void run() {
					parentBox.removeAllViews();
				}
			}, 0);
	}
	
	public Menu(final Context context) {
		init(context);

        try {
            overlayView = new ESPView(context);
            DrawCanvas(context);
        } catch (Exception e) {
            Toast.makeText(context, e.toString(), 1).show();
		}
        
        

	   
		
		
		WIDTH = dpi(456);
		HEIGHT = dpi(300);
		
		menuColor = ColorList.colorOrange();
		menulayout = new LinearLayout(context);
		menulayout.setOrientation(LinearLayout.HORIZONTAL);
		
		panelleft = new SecondPanel(context, this);
		{ // Left Panel
			menulayout.addView(panelleft, dpi(130), -1);
		}
		
		expandLine = new LinearLayout(context);
		{ // Expand
			menulayout.addView(expandLine, dpi(6), -1);
		}
		
		panelright = new MainPanel(context, this);
		{ // Menu panel
			menulayout.addView(panelright, new LinearLayout.LayoutParams(-1, -1, 1));
			panelright.setOnClose(new OnClickListener() {
				public void onClick(View v) {
					
				}
			});
		}
		
		setRainbow();
		
        lineOpen = new BottomLine(context);
        lineOpen.setCallback(new BottomLine.Callback() {
                public void onSwipe() {
                    if (isShow) {
                        hideMenu();
                    } else {
                        showMenu();
                    }
                }
            });
		
		
		
		wmManager.addView(parentBox, wmParams);
		
		parentBox.addView(menulayout, WIDTH, HEIGHT);
	}
	
	View.OnTouchListener handleMotionTouch = new View.OnTouchListener() {
        private float initX;          
        private float initY;
        private float touchX;
        private float touchY;

        double clock=0;
        @Override
        public boolean onTouch(View vw, MotionEvent ev) {
            switch (ev.getAction()) {
                case MotionEvent.ACTION_DOWN:
                    initX = wmParams.x;
                    initY = wmParams.y;
                    touchX = ev.getRawX();
                    touchY = ev.getRawY();
                    clock = System.currentTimeMillis();
                    break;
                case MotionEvent.ACTION_MOVE:
                    wmParams.x = (int)initX + (int)(ev.getRawX() - touchX);
                    wmParams.y = (int)initY + (int)(ev.getRawY() - touchY);
                    wmManager.updateViewLayout(vw, wmParams);
                    break;
                case MotionEvent.ACTION_UP:
                    /*if (isIconVisible && (System.currentTimeMillis() < (clock + 200)))
                     {
                     showMenu();
                     }*/
                    break;
            }
            return true;
        }
    };
}

