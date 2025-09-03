// I don't like java
class Test {

	public static int equal(int x, int y){
		if ((x ^= y)){
			return 1;
		}
		else {
			return 0;
		}
	}
	public static void main(String[] args){

		System.out.println(equal(5,5));

	}
}