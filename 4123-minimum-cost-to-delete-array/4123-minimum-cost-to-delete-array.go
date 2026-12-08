func minCost(nums []int) int64 {
	n := len(nums)
	if n <= 3 {
		return int64(nums[0]) + int64(nums[n-1])
	}

	cnt := 0
	for i := 1; i < n-1; i++ {
		if nums[i] < 0 {
			cnt++
		}
	}

	if cnt%2 == 0 {
		var sum int64 = 0
		for i := 1; i < n-1; i++ {
			if nums[i] < 0 {
				sum += int64(nums[i])
			}
		}
		return sum + int64(nums[0]) + int64(nums[n-1])
	}

	pre := make([]int64, n)
	suff := make([]int64, n)
	for i := 0; i < n; i++ {
		pre[i] = math.MaxInt64
		suff[i] = math.MaxInt64
	}

	var p int64 = math.MaxInt64
	for i := 1; i < n-1; i++ {
		if nums[i] >= 0 {
			if int64(nums[i]) < p {
				p = int64(nums[i])
			}
		}
		pre[i] = p
	}

	p = math.MaxInt64
	for i := n - 2; i >= 1; i-- {
		if nums[i] >= 0 {
			if int64(nums[i]) < p {
				p = int64(nums[i])
			}
		}
		suff[i] = p
	}

	var sum int64 = 0
	for i := 1; i < n-1; i++ {
		if nums[i] < 0 {
			sum += int64(nums[i])
		}
	}

	var finalans int64 = math.MaxInt64
	t := int64(nums[0]) + int64(nums[n-1])

	for i := 1; i < n-1; i++ {
		if nums[i] >= 0 {
			continue
		}
		if pre[i] != math.MaxInt64 {
			finalans = min(finalans, sum+pre[i]+t)
		}
		if suff[i] != math.MaxInt64 {
			finalans = min(finalans, sum+suff[i]+t)
		}
		finalans = min(finalans, sum-int64(nums[i])+t)
	}

	return finalans
}