# Goal: Add a simple debug

As you can see, this code appears to be all right:
<img width="1019" height="346" alt="noerro1" src="https://github.com/user-attachments/assets/0cd10e93-efca-46a1-9450-50e5633d1687" />

Even though you run the program, you don’t run into any error:
<img width="1919" height="935" alt="noerro2" src="https://github.com/user-attachments/assets/63ebc870-947e-470e-be91-719b467e380e" />

However, when you try to render some vertices, nothing will be displayed on the screen because OpenGL has already caught an error — but unfortunately, you are not seeing it.
So, you have to look line by line to find the error. That’s okay, but it might take a few minutes or even hours.

So, what can I do to easily find the error?
Well, I implemented a really simple manual debug — check it out:

<img width="1000" height="472" alt="catherro1" src="https://github.com/user-attachments/assets/7b25527c-3386-4070-8736-60e55bb19aa9" />

You can see that I have used the debug right after an OpenGL function call.
If any error is caught, the default status of the function will change, and I will know that something went wrong.

<img width="1919" height="938" alt="catcherro2" src="https://github.com/user-attachments/assets/4f18a9dc-2c23-411c-8522-d32b738cd3c6" />

Here, the error is at line 22.

I know this is a really simple debug, but for now that’s all.
Down the road, it will get better.

<img width="1919" height="909" alt="Screenshot_5" src="https://github.com/user-attachments/assets/0e2cd839-e932-4666-a434-fe14c228fb2c" />
