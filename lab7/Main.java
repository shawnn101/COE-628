package coe628.lab7;

public class Main {
    public static void main(String[] args) throws InterruptedException {
        Sync counter = new Sync(); //Original = Counter ...
        Thread threadA = new CounterThread(counter, 10);
        Thread threadB = new CounterThread(counter, 11);
        System.out.println("Starting A");
        threadA.start();
        System.out.println("Starting B");
        threadB.start();
        //threadB.join(); //Wait for B to finish if commented the 55 loops of threadB wont be executed, only 45 of threadA
        //threadA.join(); //Wait for A to finish if commented, still get complete output
        System.out.println("count: " + counter.count);
    }
}


// Compile from root of folder 628: javac coe628\lab7\*.java
// Run by: java coe628.lab7.Main

// When threadA.join() is commented out, the output is: Starting A Starting B count: 56, 58, 61, 100 (numbers vary due to thread scheduling)
// When threadB.join() is commented out, the output is: Starting A Starting B count: 100
// When both threadA.join() and threadB.join() are commented out, the output is: Starting A Starting B count: 0


// Summary: The join() method forces the main thread to wait until a specific thread has 
//          finished executing before continuing. 
//          When both threadA.join() and threadB.join() are used, 
//          the main thread waits for both threads to complete.

//           When threadA.join() is removed, the program only waits for threadB, 
//           so threadA may still be running when the result is printed, causing the output to vary.

//            When threadB.join() is removed, the program still waits for threadA, 
//            and threadB usually finishes during this time, so the result remains correct. 

//            When both join() calls are removed, 
//            the main thread does not wait for either thread and prints the result immediately

