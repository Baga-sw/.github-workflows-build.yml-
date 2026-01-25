package Weave.menu;
import Weave.Utils;
import android.content.Context;
import android.graphics.drawable.GradientDrawable;
import android.view.Gravity;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.graphics.Color;
import android.widget.ScrollView;

public class ComponentBlock extends LinearLayout {
	Context context;
	
	public LinearLayout header, line, main;
	public TextView title;
	public ScrollView scrl;
	
	public float corner = 10;
	public ComponentBlock(Context ctx, String name) {
		super(ctx);
		context = ctx;
		
		setOrientation(LinearLayout.VERTICAL);
		
		header = new LinearLayout(context);
		{ // Header Layout
			GradientDrawable head = new GradientDrawable();
			head.setCornerRadii(new float[] {corner, corner, corner, corner, 0, 0, 0, 0});
			head.setColor(ColorList.colorHeader());
			header.setBackgroundDrawable(head);
			
			title = new TextView(context);
			{ // Header title
				title.setText(name);
				title.setTextSize(11.5f);
				title.setTypeface(Utils.font(context));
				title.setTextColor(Color.WHITE);
				title.setGravity(Gravity.CENTER_VERTICAL);
				title.setPadding(20,0,0,0);
			}
			
			header.addView(title, new LayoutParams(-1, -1, 1));
		}
		
		line = new LinearLayout(context);
		{ // Line layout
			line.setBackgroundColor(ColorList.colorGrayLight());
		}
		
		main = new LinearLayout(context);
		main.setOrientation(LinearLayout.VERTICAL);
		{ // Main content view
			GradientDrawable menu = new GradientDrawable();
			menu.setCornerRadii(new float[] {0,0,0,0, corner, corner, corner, corner});
			menu.setColor(ColorList.colorBody());
			main.setBackgroundDrawable(menu);
			
			main.setPadding(10, 10, 10, 10);
			
			main.setMinimumHeight(Menu.dp(context, 20));
		}
		
		addView(header, -1, Menu.dp(context, 20));
		addView(line, -1, 2);
		
		scrl = new ScrollView(context);
		scrl.addView(main, -1, -1);
		
		addView(scrl, new LinearLayout.LayoutParams(-1, -2));
	}
}
