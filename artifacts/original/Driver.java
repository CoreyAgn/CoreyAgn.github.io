import java.util.ArrayList;
import java.util.InputMismatchException;
import java.util.Scanner;

public class Driver {
    private static ArrayList<Dog> dogList = new ArrayList<>(); // ArrayLists for both classes
    private static ArrayList<Monkey> monkeyList = new ArrayList<>();
    private static char choice = 'a'; // Using this for my option character

    public static void main(String[] args) {
    	Scanner scnr = new Scanner (System.in);
        initializeDogList();
        initializeMonkeyList();
        //Main menu
        while(choice != 'q') {
        	displayMenu();
        	choice = scnr.next().charAt(0);
        	if (choice == '1') {
        		scnr.nextLine(); //Getting rid of whitespace
        		intakeNewDog(scnr);
        	}
        	else if (choice == '2') {
        		scnr.nextLine();
        		intakeNewMonkey(scnr);
        	}
        	else if (choice == '3') {
        		scnr.nextLine();
        		reserveAnimal(scnr);
        	}
        	else if (choice == '4' || choice == '5' || choice == '6') {
        		printAnimals();
        	}
        	else if (choice == 'q') {
        		System.out.println("Good bye");
        		break;
        	}
        	else { // Input validation
        	System.out.println("Invalid option");
        	continue;
        	}
        }
    }

    // This method prints the menu options
    public static void displayMenu() {
        System.out.println("\n\n");
        System.out.println("\t\t\t\tRescue Animal System Menu");
        System.out.println("[1] Intake a new dog");
        System.out.println("[2] Intake a new monkey");
        System.out.println("[3] Reserve an animal");
        System.out.println("[4] Print a list of all dogs");
        System.out.println("[5] Print a list of all monkeys");
        System.out.println("[6] Print a list of all animals that are not reserved");
        System.out.println("[q] Quit application");
        System.out.println();
        System.out.println("Enter a menu selection");
    }


    // Adds dogs to a list for testing
    public static void initializeDogList() {
        Dog dog1 = new Dog("Spot", "German Shepherd", "male", "1", "25.6", "05-12-2019", "United States", "intake", true, "United States");
        Dog dog2 = new Dog("Rex", "Great Dane", "male", "3", "35.2", "02-03-2020", "United States", "Phase I", false, "United States");
        Dog dog3 = new Dog("Bella", "Chihuahua", "female", "4", "25.6", "12-12-2019", "Canada", "in service", false, "Canada");

        dogList.add(dog1);
        dogList.add(dog2);
        dogList.add(dog3);
    }


    // Adds monkeys to a list for testing
    //Optional for testing
    public static void initializeMonkeyList() {
    	Monkey monkey1 = new Monkey("a","b","c","d","e","f","in service", false,"Canada","i","j","k","l");
    	monkeyList.add(monkey1);
    }


    // To create new dog object
    public static void intakeNewDog(Scanner scanner) {
        System.out.println("What is the dog's name?");
        String name = scanner.nextLine();
        for(Dog dog: dogList) {
            if(dog.getName().equalsIgnoreCase(name)) {
                System.out.println("\n\nThis dog is already in our system\n\n");
                return; //returns to menu
            }
        }
        // Getting all data needed
        System.out.println("What is the dog's breed?");
        String breed = scanner.nextLine();
        System.out.println("What is the dog's gender?");
        String gender = (scanner.nextLine());
        System.out.println("What is the dog's age?");
        String age = (scanner.nextLine());
        System.out.println("What is the dog's weight");
        String weight =(scanner.nextLine());
        System.out.println("What is the dog's acquisition date?");
        String acqDate =(scanner.nextLine());
        System.out.println("What is the dogs acquisition country");
        String acqCountry = (scanner.nextLine());
        System.out.println("What is the dog's training status");
        String trainStat =(scanner.nextLine());
        Boolean reserved = null; // Reserved needs predefined
        while(true) { // Loop for exception by Boolean
        	try {
        		System.out.println("Is the dog reserved True or False");
        		reserved = scanner.nextBoolean();
        		break;
        	}
        	catch (InputMismatchException e){
        		System.out.println("Error enter True or False");
        		scanner.nextLine();
        	}
        	}
        System.out.println("What is the dogs service country");
        scanner.nextLine();
        String servCountry = (scanner.nextLine());
        dogList.add(new Dog(name,breed,gender,age,weight,acqDate,acqCountry,trainStat,reserved,servCountry)); // Creating new dog from given info
    }


        public static void intakeNewMonkey(Scanner scanner) { // Checking if monkey already in list
            System.out.println("What is the monkeys name?");
            String name = scanner.nextLine();
            for(Monkey monkey: monkeyList) {
                if(monkey.getName().equalsIgnoreCase(name)) {
                    System.out.println("\n\nThis monkey is already in our system\n\n");
                    return;
                }
            }

           System.out.println("What is the species"); // Figuring out if the species is one of the correct ones
           String species = scanner.nextLine();
           if(!species.equalsIgnoreCase("capuchin") && !species.equalsIgnoreCase("guenon") && !species.equalsIgnoreCase("macaque") && !species.equalsIgnoreCase("marmoset") &&
        		   !species.equalsIgnoreCase("squirrel monkey") && !species.equalsIgnoreCase("tamarin")) {
        			   System.out.println("This monkey can't be trained");
        			   return;
        		   }
            // Taking inputs for all needed info.
        	System.out.println("What is the monkeys gender?");
        	String gender = (scanner.nextLine());
        	System.out.println("What is the monkeys age?");
        	String age = scanner.nextLine();
        	System.out.println("What is the monkeys weight?");
        	String weight = scanner.nextLine();
        	System.out.println("What is the monkeys acquisition date?");
        	String acqDate = scanner.nextLine();
        	System.out.println("What is the acquisition country?");
        	String acqCountry = scanner.nextLine();
        	System.out.println("What is the monkeys training status");
        	String trainStat = scanner.nextLine();
        	System.out.println("What is the reserved status? answer True or False");
            Boolean reserved = null; // reserved needs predefined before the while loop
            while(true) { // Loop for exception verification
            	try {
            		reserved = scanner.nextBoolean();
            		break;
            	}
            	catch (InputMismatchException e){
            		System.out.println("Error enter True or False");
            		scanner.nextLine();
            	}
            	}
        	scanner.nextLine();
        	System.out.println("What is the monkeys service country?");
        	String servCountry = scanner.nextLine();
        	System.out.println("What is the monkeys tail length?");
        	String tailLength = scanner.nextLine();
        	System.out.println("What is the monkeys height?");
        	String height = scanner.nextLine();
        	System.out.println("What is the monkeys bodyLength?");
        	String bodyLength = scanner.nextLine();
        	monkeyList.add(new Monkey(name,gender,age,weight,acqDate,acqCountry,trainStat,reserved,servCountry,
        			tailLength,height,bodyLength,species));
            }

        // To reserve animal
        public static void reserveAnimal(Scanner scanner) {
        	boolean setres = false; // use boolean to print text if input is animal type but country not found // none
            System.out.println("Enter animal type");
            String animalType = scanner.nextLine();
        	System.out.println("Enter service country");
        	String ServCountry = scanner.nextLine();

            if(animalType.equalsIgnoreCase("dog")) { // Reserve for dogs
            	for (Dog dog: dogList) {
            		if (dog.getInServiceLocation().equalsIgnoreCase(ServCountry) && !dog.getReserved()) {
            			dog.setReserved(true);
            			System.out.println(dog.getName() + " set to reserved");
            			setres = true; // For validation
            			break;
            		}
            	}
            	if (!setres) {
        		System.out.println("No animal found");
            	}
            }
            else if(animalType.equalsIgnoreCase("Monkey")) { // Reserve for monkeys
            	for (Monkey monkey: monkeyList) {
            		if (monkey.getInServiceLocation().equalsIgnoreCase(ServCountry) && !monkey.getReserved()) {
            			monkey.setReserved(true);
            			System.out.println(monkey.getName() + " set to reserved");
            			setres = true; // For validation
            			break;
            		}
            		}
            	if (!setres) { // If no monkeys in country or country doesnt exist this prints
        		System.out.println("No animal found");
            	}
            	}
            else { // if animal type not accepted
            	System.out.println("No animal found");
            }
}

        public static void printAnimals() {
        	// Uses the choice to print each type of list
            if (choice == '4') {
            for (Dog dog: dogList) {
            	System.out.println("Name: " + dog.getName() + " Training status: " + dog.getTrainingStatus() + " Acquistion Location : " +
            dog.getAcquisitionLocation() + " Reserved status: " + dog.getReserved());
            }
        }
            else if (choice == '5') {
            for (Monkey monkey: monkeyList) {
            	System.out.println("Name: " + monkey.getName() + " Training status: " + monkey.getTrainingStatus() + " Acquistion Location : " +
            monkey.getAcquisitionLocation() + " Reserved status: " + monkey.getReserved());
            }
        }
            /* Printing if the animal is available. Prompt says to print name status acquisition country and reserved
            but if in this list then reserved is false but added anyways */
            else if (choice == '6') {
            for (Dog dog: dogList ) {
            	if (dog.getTrainingStatus().equalsIgnoreCase("in service") && !dog.getReserved()) {
            		System.out.println("Name: " + dog.getName() + " Training status: " + dog.getTrainingStatus() +
            				" Acquisition location: " + dog.getAcquisitionLocation() + " Reserved status: " + dog.getReserved());
            	}
            }
            for (Monkey monkey: monkeyList) {
            	if (monkey.getTrainingStatus().equalsIgnoreCase("in service") && !monkey.getReserved()) {
            		System.out.println("Name: " + monkey.getName() + " Training status: " + monkey.getTrainingStatus() +
            				" Acquisition location: " + monkey.getAcquisitionLocation() + " Reserved status: " + monkey.getReserved());
            	}
            }
            }
     }
}

