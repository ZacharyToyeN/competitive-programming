# MALDING OVER THIS ASHADGSGFADSFHDBTDGTFG D GHTNHGDRWETVGRNH G YRWESGBF CGNGBFBHT#W ESGDBFC XCFGESRDGFVDFSGERS GB VBH NTDBFX


class Solution:

    def trap(self, height) -> int:
        peak_index = -1
        peak = height[peak_index]
        totalWater = 0
        while 1 < len(height):
            peak_index = 0
            peak = height[peak_index+1]

            #print(peak_index,len(height)) # DEBUG
            for i in range(peak_index,len(height)):

                print("Count", i,"\tPeak_index", peak_index, "\tI of height", height[i], "\tPeak", peak) # DEBUG
    
                if height[i] >= peak:
                    #print(i) # DEBUG
                    #print(height[peak_index:count],peak_index,count) # DEBUG
                    #if len(height[peak_index:i+1]) > 2:
                    totalWater += Solution.water(height[peak_index:i+1])
                    peak_index, peak = i, height[i]
                # For loop needs to be change to a "forwhile" loop or something i need it to run while len(height) > 0, but stop if len(height) > 2.
                #height = height[i:]

            # NEED A WAY TO SUBTRACT 1 from the peak_index
            height = height[peak_index:]
            height[0] -= 1
            #height[::-1]
            #print("HEIGHT",height,height[peak_index])
            #height[peak_index] = peak-1
            print(height)
            #Why?
            #peak = height[peak_index-1]
            #peak_index += 1
            #peak -= 1

        return totalWater




    def water(arr):
        print(arr) # DEBUG
        if len(arr) in [0,1,2]:
            return 0
        # Find height and width of water pool
        width = len(arr)-2
        if arr[0] > arr[-1]:
            height = arr[-1]
        else:
            height = arr[0]
        arr.pop(0)
        arr.pop(-1)
        print("Added Water:", width * height - sum(arr)) # DEBUG
        return width * height - sum(arr)

print("Water: ", Solution.trap(0,[4,2,3]))
#print("WATER",Solution.trap(0,[0,1,0,2,1,0,1,3,2,1,2,1]))




"""
    def trap(self, height: List[int]) -> int:

        peak_index = 0
        peak = height[peak_index]
        totalWater = 0

        for count, i in enumerate(height,1):
            #print("Count",count, peak_index)
            if i >= peak:
                #print(i)
                #print(height[peak_index:count],peak_index,count)
                totalWater += Solution.water(height[peak_index:count])
                peak_index, peak = count-1, i
        return totalWater



    def trap(self, height) -> int:
        peak_index = 0
        peak = height[peak_index]
        totalWater = 0

        while len(height) > 2:
            peak_index = 0
            peak = height[peak_index]
            for i in range(len(height)):
                print("DEBUG",len(height),i)
                print("Count", i,"\tPeak_index", peak_index, "\tI of height", height[i], "\tPeak", peak) # DEBUG
                print(f"height: {height}")
                if height[i] >= peak:
                    totalWater += Solution.water(height[peak_index-2:i+1])
                    peak_index = i
                    peak = height[peak_index]
                    print(height,height[peak_index:i+1],height[i:])
                    height = height[i:]
            if len(height) > 0:
                print(height)
                height[0] -= 1
                if height[0] == 0:
                    height = height[1:]
        return totalWater
    #cant find len 3
"""