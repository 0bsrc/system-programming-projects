use std::env;
use std::process;

/* When you install rust, precompiled files (.rlib files) are installed into your hard-drive. 
 * Those files contains machine code and metadata (declarations, types and ecc...)*
 * Usually they live inside ~/.rustup/toolchains/.../lib/rustlib/)./ */

/* std::env is a library used for managing the current process environment */

/* Under the hood rust still calls libc functions cuz */

// IMMUTABLE OPTION

const OPTIONS: [&str; 4] = ["--upper", "-u", "--reverse", "-r"];

// &[String] is a sort of array of strings, whose dimension is known at runtime. It's a slice of strings. Borrowed data
// [&str; 4] is an array of strings whose size is fixed, and who is already known at compile time. Owned by the variable itself.

fn main() {

    let mut args: Vec<String> = env::args().collect();

    /*Vec<String> is a sort of array of strings, in particular it's a dynamically sized array-like collection.
     * env::args gives us an iterator. It basically just gives us every single argument. 
     * I need .collect() to collect all the arguments. */

    /* KNOW THE DIFFERENCE */

    // 1. String
    // let stringa = String::from("Hello"); 
    // `stringa` refers to a sequence of characters, particularly to the first value of this sequence 
    // + the pointer to it in the heap allocation (String is dynamically allocated)
    // + the capacity of that sequence (the max amount of characters that can be allocated before needing a reallocation)
    // + length - Current number of characters 
    //
    // stringa lives in the stack (contains info such as : pointer to the buffer containing "hello" in the heap, length, capacity of the string)
    // "Hello" lives inside the heap
    
    // 2. &stringa
    // let value = String::from("CIAO");
    // let stringa: &str = &value;
    // stringa is a reference to data contained inside value. Particularly it's a slice of that data.
    // stringa sort of borrow the value.
    // The ownership still belongs to the value variable.
    // &str indicates the variable type.
    // This is also called a slice of the original data because its a combination of pointer (to the value in heap) + length.
    //
    // &str itself, meaning the portion of memory containing info such as pointer to the buffer of
    // the variable in the heap + length of string + capacity, lives inside the stack, while the
    // value to which it points to (the buffer) lives inside the heap 

    // 3. Vec<T>, Dynamically Sized Collection
    // A collection of values who is dynamically stored in memory.
    // let mut numbers: Vec<i32> = vec![1, 2, 3]
    
    // 4. &[String]
    // It points to the first value of a slice of strings and its length (so this is a slice, just a reference). Immutable
    
    // 5. &mut[String]
    // Same thing as before, but mutable.

    /* What the hell is this for? : ! */
    // ! indicates that the function is a macro and not an ordinary one:
    // macro -> execute pre-compilation by replacing part of code with text
    // function -> execution in runtime
    
    /* ERROR HANDLING */

    // No arguments
    
    if args.len() == 1 {
        eprintln!("Usage: {} [--upper|-u] [--reverse|-r] [ARGUMENT...]", args[0]);
        process::exit(1);

        /*eprintln!() is a macro used for errors handling*/
    }

    // Unknown options

    match verify_unknown_options(&args) {
        Ok(()) => {},
        Err(msg) => {
            eprintln!("{msg}");
        }
    }

    /* A function like this :  fn function_name() -> Result<(), String> {} can returns two different values: 
     * - (), that's similar to void, no return value (Ok(()) is equivalent to ())
     * - Err(String), meaning the function had an error that is returned as a string message
     *
     * match is a sort of c's switch:
     * match check_age(15) {
     *  Ok(()) => println!("Great"),
     *  Err(msg) => println!("Error: {ms}),
     * }
     * */

    /* UPPERCASE AND LOWERCASE OPTIONS */
    
    let uppercase_enabled = contains_option(&args, "--upper", "-u");
    let reverse_enabled = contains_option(&args, "--reverse", "-r");

    // UPPERCASE

    if uppercase_enabled {
        for arg in args.iter_mut().skip(1) {
            if !is_known_option(arg.as_str()) {
                to_upper(arg); // args.iter_mut() converts the elements from str to &mut String
            }
        }
    }

    // Print everything
    
    print_everything(&args, reverse_enabled);

}

fn verify_unknown_options(args: &[String]) -> Result<(), String> {
    for argument in args.iter().skip(1) {
        if argument.starts_with('-') && !is_known_option(argument.as_str()) {
            return Err(format!(
                "Error: Unknown option '{}' for command '{}'.",
                argument, args[0]
            ));
        }
    }

    Ok(())
}

fn contains_option(args: &[String], full: &str, short: &str) -> bool {

    args.iter().skip(1).any(|argument| {
        argument.as_str() == full || argument.as_str() == short
        // as_str() is needed because the function itself expect a &str. as_str() converts str into &str, that `borrows` the data.
    })

    // All this block of code returns a bool because that's what .any() does
}

fn is_known_option(arg: &str) -> bool {

    OPTIONS.iter().any(|option| {
        *option == arg
    })

    // Remember that option is of type &&str, so you need *option to get a &str type
    // WHY?: OPTIONS is a sort of collection of &str values. In the .any() function the `option` are
    // just references to those values.
    //
    // you cannot say &str == &str -> their size at compile time is unknown. 
    // The size of &str is already known at compile time, it's a 16Byte data containg the pointer (to the buffer in
    // the heap) + length of the string.
}

fn to_upper(argument: &mut String){
    argument.make_ascii_uppercase();
}

fn print_everything(args: &[String], reverse_enabled: bool) {

    // Create a list of indices for the arguments that are not options

    let mut indices: Vec<usize> = (0..args.len()).filter(|index| {
        *index == 0 || !is_known_option(args[*index].as_str())  
    }).collect();

    // filter() index values are &usize, just a reference to the indices. 
    // For this reason we use *index (dereference). index is &usize meaning a reference to the usize value, so to access its value we need to dereference
    // 0 is of type usize, so we need to dereference index -> *index == 0 -> usize == usize

    if reverse_enabled {
        indices.reverse();
    }

    // Print banner 
    println!("=== ARGC / ARGV INSPECTOR ===\n");

    println!("argc = {}", args.len());

    for index in indices.iter() {

        let argument = &args[*index]; // here & is needed because args is just a reference, it's borrowed data
        
        println!("\n[INDEX {}]", *index);
        println!("Value :       {}", argument); // WHY argument?? Shouldn't it be *argument? Well, you could use *argument instead, 
                                          // but the rust compiler, in order to maintain the code clean, handles the
                                          // dereference by itself. 
        println!("Byte Length : {}", argument.len());
        println!("Address :     {:p}", argument.as_ptr()); // println!("{}") is meant for
                                                           // human-readable data. By default,
                                                           // without using :p, it doesn't allow you
                                                           // to print raw hex values.
        // argument.as_ptr() returns the address of the buffer containing the actual value for that borrowed data, in the heap
        // &argument would give you the address for the portion of memory that contains the pointer
        // to the buffer in the heap, the length of the string and the capacity of the string.
    }

    let total_args_without_options = indices.len();
    println!("\n=== SUMMARY ===");
    println!("Arguments excluding argv[0]:       {}", total_args_without_options-1);
    println!("Total arguments including argv[0]: {}", total_args_without_options);  
}


